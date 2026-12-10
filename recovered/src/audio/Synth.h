// 復元ヘッダー（2026-12-10）: Release ビルド 2026-11-22 の PDB から型情報を書き戻したもの。
// 引数名・既定値・inline 関数・コメントは PDB に残らないため失われています。// +N はメンバーのオフセット。
#pragma once
#include <filesystem>
#include <string>
#include <vector>

namespace Synth {

enum class Wave {
    Sine = 0,
    Triangle = 1,
    Square = 2,
    Saw = 3,
};

struct BgmParams {  // sizeof 168
public:
    double slotSec;  // +0
    int slotsPerBar;  // +8
    int bars;  // +12
    std::string kick;  // +16
    std::string snare;  // +48
    std::string hat;  // +80
    float kickVolume;  // +112
    float snareVolume;  // +116
    float hatVolume;  // +120
    std::vector<double> droneMidi;  // +128
    Synth::Wave droneWave;  // +152
    float droneVolume;  // +156
    float masterGain;  // +160
};

struct NoteParams {  // sizeof 24
public:
    Synth::Wave wave;  // +0
    float volume;  // +4
    float attackMs;  // +8
    float decayMs;  // +12
    float sustain;  // +16
    float releaseMs;  // +20
};


Wave ParseWave(const std::string& s, Wave fallback);
std::vector<float> MakeBaseBgm(const BgmParams& p, int sampleRate);   // ドラム＋ドローンの土台BGMを合成
std::vector<float> MakeNote(double midi, double seconds, const NoteParams& p, int sampleRate);
bool WriteWav16(const std::filesystem::path& path, const std::vector<float>& samples, int sampleRate);

}  // namespace Synth
