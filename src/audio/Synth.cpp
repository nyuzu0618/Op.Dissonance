#include "audio/Synth.h"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdint>
#include <fstream>
#include <system_error>

namespace Synth {
namespace {

constexpr double kPi = 3.14159265358979323846;

double MidiToHz(double midi)
{
    return 440.0 * std::pow(2.0, (midi - 69.0) / 12.0);
}

// phase は 0〜1（1周期）
double Osc(Wave w, double phase)
{
    const double f = phase - std::floor(phase);
    switch (w) {
    case Wave::Sine: return std::sin(2.0 * kPi * f);
    case Wave::Triangle: return f < 0.5 ? (4.0 * f - 1.0) : (3.0 - 4.0 * f);
    case Wave::Square: return f < 0.5 ? 1.0 : -1.0;
    case Wave::Saw: return 2.0 * f - 1.0;
    }
    return 0.0;
}

// 再現できる白色雑音（xorshift）
struct Noise {
    uint32_t s = 0x12345678u;
    double Next()
    {
        s ^= s << 13;
        s ^= s >> 17;
        s ^= s << 5;
        return static_cast<double>(s) / 2147483647.5 - 1.0;
    }
};

bool Hit(const std::string& pattern, int slot)
{
    if (pattern.empty()) return false;
    const char c = pattern[static_cast<size_t>(slot) % pattern.size()];
    return c == 'x' || c == 'X';
}

// 1打ぶんの音を、ループの長さで折り返して足す（つなぎ目で尾が切れない）
template <class F>
void AddHit(std::vector<float>& out, size_t start, size_t len, F&& gen)
{
    const size_t n = out.size();
    if (n == 0) return;
    for (size_t i = 0; i < len; ++i) {
        out[(start + i) % n] += static_cast<float>(gen(i));
    }
}

}  // namespace

Wave ParseWave(const std::string& s, Wave fallback)
{
    std::string t;
    for (char c : s) {
        if (!std::isspace(static_cast<unsigned char>(c))) t += static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    }
    if (t == "sine") return Wave::Sine;
    if (t == "triangle" || t == "tri") return Wave::Triangle;
    if (t == "square" || t == "pulse") return Wave::Square;
    if (t == "saw" || t == "sawtooth") return Wave::Saw;
    return fallback;
}

std::vector<float> MakeBaseBgm(const BgmParams& p, int sampleRate)
{
    const int slots = std::max(1, p.slotsPerBar) * std::max(1, p.bars);
    const double totalSec = p.slotSec * slots;
    const size_t total = static_cast<size_t>(std::llround(totalSec * sampleRate));
    std::vector<float> out(total, 0.0f);
    if (total == 0) return out;
    const double sr = static_cast<double>(sampleRate);

    Noise noise;
    for (int s = 0; s < slots; ++s) {
        const int inBar = s % std::max(1, p.slotsPerBar);
        const size_t start = static_cast<size_t>(std::llround(s * p.slotSec * sr));

        if (Hit(p.kick, inBar)) {
            // 150Hz → 45Hz に下がるサイン
            double phase = 0.0;
            AddHit(out, start, static_cast<size_t>(0.25 * sr), [&](size_t i) {
                const double t = i / sr;
                const double hz = 45.0 + 105.0 * std::exp(-t * 30.0);
                phase += hz / sr;
                return std::sin(2.0 * kPi * phase) * std::exp(-t * 14.0) * p.kickVolume;
            });
        }
        if (Hit(p.snare, inBar)) {
            AddHit(out, start, static_cast<size_t>(0.18 * sr), [&](size_t i) {
                const double t = i / sr;
                const double body = std::sin(2.0 * kPi * 185.0 * t) * std::exp(-t * 30.0) * 0.5;
                const double rattle = noise.Next() * std::exp(-t * 22.0);
                return (body + rattle) * p.snareVolume;
            });
        }
        if (Hit(p.hat, inBar)) {
            double prev = 0.0;
            AddHit(out, start, static_cast<size_t>(0.05 * sr), [&](size_t i) {
                const double t = i / sr;
                const double n = noise.Next();
                const double hp = n - prev;  // 簡単な高域通過
                prev = n;
                return hp * 0.5 * std::exp(-t * 90.0) * p.hatVolume;
            });
        }
    }

    // ドローン：ループの長さでちょうど周期が終わる周波数に丸め、つなぎ目で途切れないようにする
    if (!p.droneMidi.empty() && p.droneVolume > 0.0f) {
        const double each = p.droneVolume / static_cast<double>(p.droneMidi.size());
        for (double midi : p.droneMidi) {
            const double cycles = std::max(1.0, std::round(MidiToHz(midi) * totalSec));
            const double hz = cycles / totalSec;
            for (size_t i = 0; i < total; ++i) {
                out[i] += static_cast<float>(Osc(p.droneWave, hz * (i / sr)) * each);
            }
        }
    }

    for (float& v : out) v = std::clamp(v * p.masterGain, -1.0f, 1.0f);
    return out;
}

std::vector<float> MakeNote(double midi, double seconds, const NoteParams& p, int sampleRate)
{
    const double sr = static_cast<double>(sampleRate);
    const double a = std::max(0.0, p.attackMs / 1000.0);
    const double d = std::max(0.0, p.decayMs / 1000.0);
    const double r = std::max(0.0, p.releaseMs / 1000.0);
    const double hold = std::max(0.0, seconds);
    const double sus = std::clamp(static_cast<double>(p.sustain), 0.0, 1.0);
    const size_t total = static_cast<size_t>(std::llround((hold + r) * sr));
    const double hz = MidiToHz(midi);

    std::vector<float> out(total, 0.0f);
    for (size_t i = 0; i < total; ++i) {
        const double t = i / sr;
        // 鳴らしているあいだの包絡（A → D → S）
        auto adsAt = [&](double x) {
            if (x < a) return a > 0.0 ? x / a : 1.0;
            if (x < a + d) return d > 0.0 ? 1.0 - (1.0 - sus) * ((x - a) / d) : sus;
            return sus;
        };
        double env;
        if (t < hold) {
            env = adsAt(t);
        } else {
            const double startLevel = adsAt(hold);
            env = r > 0.0 ? startLevel * (1.0 - (t - hold) / r) : 0.0;
        }
        out[i] = static_cast<float>(std::clamp(Osc(p.wave, hz * t) * env * p.volume, -1.0, 1.0));
    }
    return out;
}

bool WriteWav16(const std::filesystem::path& path, const std::vector<float>& samples, int sampleRate)
{
    std::error_code ec;
    if (path.has_parent_path()) std::filesystem::create_directories(path.parent_path(), ec);

    std::ofstream f(path, std::ios::binary);
    if (!f) return false;

    auto u32 = [&](uint32_t v) { f.write(reinterpret_cast<const char*>(&v), 4); };
    auto u16 = [&](uint16_t v) { f.write(reinterpret_cast<const char*>(&v), 2); };
    const uint32_t dataBytes = static_cast<uint32_t>(samples.size() * 2);

    f.write("RIFF", 4);
    u32(36 + dataBytes);
    f.write("WAVE", 4);
    f.write("fmt ", 4);
    u32(16);
    u16(1);  // PCM
    u16(1);  // モノラル
    u32(static_cast<uint32_t>(sampleRate));
    u32(static_cast<uint32_t>(sampleRate) * 2);
    u16(2);
    u16(16);
    f.write("data", 4);
    u32(dataBytes);
    for (float v : samples) {
        const int s = static_cast<int>(std::lround(std::clamp(v, -1.0f, 1.0f) * 32767.0f));
        u16(static_cast<uint16_t>(static_cast<int16_t>(s)));
    }
    return static_cast<bool>(f);
}

}  // namespace Synth
