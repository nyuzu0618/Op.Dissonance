// 仮音源の合成（土台BGM＝ドラム＋ドローン、音符の音）と wav の書き出し。
// 宣言は recovered/src/audio/Synth.h（11/22 ビルドの PDB から復元）に合わせている。
// サンプルは -1〜1 の float、モノラル。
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

struct BgmParams {
public:
    double slotSec = 0.125;  // 1マスの秒数
    int slotsPerBar = 16;
    int bars = 1;
    // 1文字＝1マス。x で鳴らす。小節の長さより短ければ繰り返す
    std::string kick = "x...x...x...x...";
    std::string snare = "....x.......x...";
    std::string hat = "x.x.x.x.x.x.x.x.";
    float kickVolume = 0.9f;
    float snareVolume = 0.5f;
    float hatVolume = 0.25f;
    std::vector<double> droneMidi = {36.0, 48.0};
    Synth::Wave droneWave = Wave::Triangle;
    float droneVolume = 0.25f;
    float masterGain = 0.8f;
};

struct NoteParams {
public:
    Synth::Wave wave = Wave::Triangle;
    float volume = 0.35f;
    float attackMs = 4.0f;
    float decayMs = 80.0f;
    float sustain = 0.7f;
    float releaseMs = 30.0f;
};

// sine / triangle / square（pulse も可） / saw。大文字小文字は区別しない。読めなければ fallback。
Wave ParseWave(const std::string& s, Wave fallback);
// ドラム＋ドローンの土台BGMを合成する。長さは slotSec * slotsPerBar * bars。ループのつなぎ目で切れないようにする。
std::vector<float> MakeBaseBgm(const BgmParams& p, int sampleRate);
// midi の音を seconds 秒鳴らし、そのあと releaseMs で消える音を作る。
std::vector<float> MakeNote(double midi, double seconds, const NoteParams& p, int sampleRate);
// 16bit モノラルの wav を書き出す。
bool WriteWav16(const std::filesystem::path& path, const std::vector<float>& samples, int sampleRate);

}  // namespace Synth
