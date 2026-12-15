#include "audio/SoundBank.h"

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <filesystem>
#include <system_error>

#include "audio/Synth.h"
#include "core/Config.h"
#include "core/DxInclude.h"
#include "core/Paths.h"
#include "core/Text.h"

const int SoundBank::kDegrees = 7;
const int SoundBank::kOctaves = 3;  // ベースの音から上へ 0〜2 オクターブ（Q14 の仮の判断）

namespace {

constexpr int kSampleRate = 44100;

// 長調の音階（ド レ ミ ファ ソ ラ シ）の半音数
constexpr int kScale[7] = {0, 2, 4, 5, 7, 9, 11};
constexpr const char* kLetter[7] = {"C", "D", "E", "F", "G", "A", "B"};
constexpr const wchar_t* kDegreeName[7] = {L"ド", L"レ", L"ミ", L"ファ", L"ソ", L"ラ", L"シ"};

std::string PathToAnsi(const std::filesystem::path& p)
{
    try {
        return p.string();
    } catch (...) {
        return {};
    }
}

std::filesystem::path Utf8Path(const std::string& s)
{
    return std::filesystem::path(Text::Utf8ToWide(s));
}

// float サンプルを 16bit モノラルの wav イメージにする（LoadSoundMemByMemImage 用）
std::vector<uint8_t> MakeWavImage(const std::vector<float>& samples, int sampleRate)
{
    const uint32_t dataBytes = static_cast<uint32_t>(samples.size() * 2);
    std::vector<uint8_t> img;
    img.reserve(44 + dataBytes);
    auto bytes = [&](const void* p, size_t n) {
        const uint8_t* b = static_cast<const uint8_t*>(p);
        img.insert(img.end(), b, b + n);
    };
    auto u32 = [&](uint32_t v) { bytes(&v, 4); };
    auto u16 = [&](uint16_t v) { bytes(&v, 2); };
    bytes("RIFF", 4);
    u32(36 + dataBytes);
    bytes("WAVE", 4);
    bytes("fmt ", 4);
    u32(16);
    u16(1);
    u16(1);
    u32(static_cast<uint32_t>(sampleRate));
    u32(static_cast<uint32_t>(sampleRate) * 2);
    u16(2);
    u16(16);
    bytes("data", 4);
    u32(dataBytes);
    for (float v : samples) {
        const int s = static_cast<int>(std::lround(std::clamp(v, -1.0f, 1.0f) * 32767.0f));
        u16(static_cast<uint16_t>(static_cast<int16_t>(s)));
    }
    return img;
}

int LoadGenerated(const std::vector<float>& samples, int bufferNum)
{
    if (samples.empty()) return -1;
    const std::vector<uint8_t> img = MakeWavImage(samples, kSampleRate);
    return LoadSoundMemByMemImage(img.data(), img.size(), bufferNum);
}

struct ExportSettings {
    bool write = false;
    std::filesystem::path dir;
};

// ファイルがあれば読む。無い・読めないときは gen() で合成して作る（必要なら wav に書き出す）。
template <class Gen>
int LoadOrGenerate(const std::filesystem::path& file, int bufferNum, const ExportSettings& ex,
                   bool& generated, Gen&& gen)
{
    generated = false;
    std::error_code ec;
    if (std::filesystem::exists(file, ec)) {
        const int h = LoadSoundMem(PathToAnsi(file).c_str(), bufferNum);
        if (h != -1) return h;
        AppLogAdd("[SoundBank] 読み込み失敗。仮音源を生成します: %s\n", PathToAnsi(file).c_str());
    } else {
        AppLogAdd("[SoundBank] ファイルが無いので仮音源を生成します: %s\n", PathToAnsi(file).c_str());
    }

    generated = true;
    const std::vector<float> samples = gen();
    if (ex.write) {
        const std::filesystem::path out = ex.dir / file.filename();
        if (!Synth::WriteWav16(out, samples, kSampleRate)) {
            AppLogAdd("[SoundBank] wav を書き出せませんでした: %s\n", PathToAnsi(out).c_str());
        }
    }
    return LoadGenerated(samples, bufferNum);
}

std::string ReplaceAll(std::string s, const std::string& from, const std::string& to)
{
    for (size_t pos = 0; (pos = s.find(from, pos)) != std::string::npos; pos += to.size()) {
        s.replace(pos, from.size(), to);
    }
    return s;
}

int VolumePal(int percent)
{
    return std::clamp(static_cast<int>(std::lround(percent * 255.0 / 100.0)), 0, 255);
}

}  // namespace

bool SoundBank::Load(const BeatTiming& timing)
{
    Release();

    IniFile ini;
    if (!ini.Load(Paths::Data("audio.ini"))) {
        AppLogAdd("data/audio.ini が読めません。既定値で生成します\n");
        ini.Clear();
    }

    ExportSettings ex;
    ex.write = ini.GetBool("export", "write_wav", false);
    ex.dir = Paths::Root() / Utf8Path(ini.GetString("export", "dir", "assets/仮/generated"));

    // ---- 土台BGM
    Synth::BgmParams bp;
    bp.slotSec = timing.SlotMs() / 1000.0;
    bp.slotsPerBar = timing.SlotsPerBar();
    bp.bars = timing.barsPerLoop;
    bp.kick = ini.GetString("bgm", "kick", bp.kick);
    bp.snare = ini.GetString("bgm", "snare", bp.snare);
    bp.hat = ini.GetString("bgm", "hat", bp.hat);
    bp.kickVolume = ini.GetFloat("bgm", "kick_volume", bp.kickVolume);
    bp.snareVolume = ini.GetFloat("bgm", "snare_volume", bp.snareVolume);
    bp.hatVolume = ini.GetFloat("bgm", "hat_volume", bp.hatVolume);
    if (ini.Has("bgm", "drone_midi")) {
        bp.droneMidi.clear();
        for (int m : ConfigParse::ToIntList(ini.GetString("bgm", "drone_midi", ""))) bp.droneMidi.push_back(m);
    }
    bp.droneWave = Synth::ParseWave(ini.GetString("bgm", "drone_wave", "triangle"), bp.droneWave);
    bp.droneVolume = ini.GetFloat("bgm", "drone_volume", bp.droneVolume);
    bp.masterGain = ini.GetFloat("bgm", "master_gain", bp.masterGain);

    bool bgmGenerated = false;
    const std::filesystem::path bgmFile = Paths::Assets(Utf8Path(ini.GetString("bgm", "file", "bgm_base.wav")));
    bgm_ = LoadOrGenerate(bgmFile, 1, ex, bgmGenerated, [&] { return Synth::MakeBaseBgm(bp, kSampleRate); });
    if (bgm_ == -1) {
        AppLogAdd("[SoundBank] 土台BGMを用意できませんでした\n");
        Release();
        return false;
    }

    // ---- 音符の音
    baseMidi_ = ini.GetInt("note", "base_midi", 60);
    lengthSlots_.clear();
    for (int s : ConfigParse::ToIntList(ini.GetString("note", "lengths", "1,2,4"))) {
        if (s > 0) lengthSlots_.push_back(s);
    }
    if (lengthSlots_.empty()) lengthSlots_ = {1, 2, 4};

    Synth::NoteParams np;
    np.wave = Synth::ParseWave(ini.GetString("note", "wave", "triangle"), np.wave);
    np.volume = ini.GetFloat("note", "volume", np.volume);
    np.attackMs = ini.GetFloat("note", "attack_ms", np.attackMs);
    np.decayMs = ini.GetFloat("note", "decay_ms", np.decayMs);
    np.sustain = ini.GetFloat("note", "sustain", np.sustain);
    np.releaseMs = ini.GetFloat("note", "release_ms", np.releaseMs);
    const std::string pattern = ini.GetString("note", "file_pattern", "note_{name}_{len}.wav");
    const int buffers = std::max(1, ini.GetInt("buffers", "note", 4));

    const int lengths = LengthCount();
    notes_.assign(static_cast<size_t>(kDegrees * kOctaves * lengths), -1);
    int generatedNotes = 0;
    int loadedNotes = 0;
    for (int o = 0; o < kOctaves; ++o) {
        for (int d = 0; d < kDegrees; ++d) {
            const int midi = baseMidi_ + o * 12 + kScale[d];
            for (int l = 0; l < lengths; ++l) {
                std::string name = ReplaceAll(pattern, "{name}", NoteName(d, o));
                name = ReplaceAll(name, "{pitch}", std::to_string(midi));
                name = ReplaceAll(name, "{len}", std::to_string(lengthSlots_[static_cast<size_t>(l)]));
                const double seconds = lengthSlots_[static_cast<size_t>(l)] * timing.SlotMs() / 1000.0;

                bool gen = false;
                const int h = LoadOrGenerate(Paths::Assets(Utf8Path(name)), buffers, ex, gen,
                                             [&] { return Synth::MakeNote(midi, seconds, np, kSampleRate); });
                if (h == -1) {
                    AppLogAdd("[SoundBank] 音符の音を用意できませんでした: %s\n", name.c_str());
                    Release();
                    return false;
                }
                notes_[static_cast<size_t>(NoteIndex(d, o, l))] = h;
                (gen ? generatedNotes : loadedNotes)++;
            }
        }
    }

    summary_ = Text::Format(L"BGM %s %lldms / 音符 %d（生成 %d・読込 %d）重ね %d",
                            bgmGenerated ? L"生成" : L"読込", static_cast<long long>(GetSoundTotalTime(bgm_)),
                            static_cast<int>(notes_.size()), generatedNotes, loadedNotes, buffers);
    AppLogAdd("[SoundBank] 準備完了：BGM %s、音符 %d（生成 %d・読込 %d）\n",
              bgmGenerated ? "生成" : "読込", static_cast<int>(notes_.size()), generatedNotes, loadedNotes);

    ApplyVolume();
    return true;
}

void SoundBank::Release()
{
    if (bgm_ != -1) {
        DeleteSoundMem(bgm_);
        bgm_ = -1;
    }
    for (int h : notes_) {
        if (h != -1) DeleteSoundMem(h);
    }
    notes_.clear();
    summary_.clear();
}

void SoundBank::ApplyVolume()
{
    IniFile config;
    config.Load(Paths::ConfigFile());  // 読めなければ既定値（80）
    const int master = std::clamp(config.GetInt("audio", "master_volume", 80), 0, 100);
    const int bgmVol = std::clamp(config.GetInt("audio", "bgm_volume", 80), 0, 100);
    const int seVol = std::clamp(config.GetInt("audio", "se_volume", 80), 0, 100);

    if (bgm_ != -1) ChangeVolumeSoundMem(VolumePal(master * bgmVol / 100), bgm_);
    const int se = VolumePal(master * seVol / 100);
    for (int h : notes_) {
        if (h != -1) ChangeVolumeSoundMem(se, h);
    }
}

int SoundBank::BgmHandle() const { return bgm_; }
int SoundBank::LengthCount() const { return static_cast<int>(lengthSlots_.size()); }

int SoundBank::LengthSlots(int lengthIndex) const
{
    if (lengthIndex < 0 || lengthIndex >= LengthCount()) return 0;
    return lengthSlots_[static_cast<size_t>(lengthIndex)];
}

int SoundBank::LengthIndexFromSlots(int slots) const
{
    for (int i = 0; i < LengthCount(); ++i) {
        if (lengthSlots_[static_cast<size_t>(i)] == slots) return i;
    }
    return -1;
}

bool SoundBank::PlayNote(int degree, int octave, int lengthIndex) const
{
    const int idx = NoteIndex(degree, octave, lengthIndex);
    if (idx < 0 || idx >= static_cast<int>(notes_.size())) return false;
    const int h = notes_[static_cast<size_t>(idx)];
    if (h == -1) return false;
    // BufferNum を複数にしてあるので、鳴っている途中でも重ねて鳴る
    return PlaySoundMem(h, DX_PLAYTYPE_BACK, TRUE) != -1;
}

const wchar_t* SoundBank::DegreeName(int degree)
{
    if (degree < 0 || degree >= kDegrees) return L"?";
    return kDegreeName[degree];
}

std::string SoundBank::NoteName(int degree, int octave) const
{
    if (degree < 0 || degree >= kDegrees) return "?";
    const int midi = baseMidi_ + octave * 12 + kScale[degree];
    const int octaveNo = static_cast<int>(std::floor((midi - kScale[degree]) / 12.0)) - 1;  // MIDI 60 = C4
    return std::string(kLetter[degree]) + std::to_string(octaveNo);
}

const std::wstring& SoundBank::Summary() const { return summary_; }

int SoundBank::NoteIndex(int degree, int octave, int lengthIndex) const
{
    if (degree < 0 || degree >= kDegrees || octave < 0 || octave >= kOctaves ||
        lengthIndex < 0 || lengthIndex >= LengthCount()) {
        return -1;
    }
    return (octave * kDegrees + degree) * LengthCount() + lengthIndex;
}
