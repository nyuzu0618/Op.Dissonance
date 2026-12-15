// 土台BGMと音符の音（7音 × オクターブ × 長さ）を用意して鳴らす。
// wav が無い・読めないときは Synth で合成した仮音源を使う。設定は data/audio.ini。
// 宣言は recovered/src/audio/SoundBank.h（11/22 ビルドの PDB から復元）に合わせている。
#pragma once
#include <string>
#include <vector>
#include "audio/BeatTypes.h"

class SoundBank {
public:
    // DxLib_Init の後に呼ぶ。BGM の長さは timing.LoopMs() にそろえて生成する。
    bool Load(const BeatTiming& timing);
    void Release();
    // config.ini の [audio] master_volume・bgm_volume・se_volume（0〜100）を反映する。
    void ApplyVolume();
    int BgmHandle() const;
    int LengthCount() const;                 // 長さの種類の数（[note] lengths の数）
    int LengthSlots(int lengthIndex) const;  // その長さのマス数（範囲外は 0）
    int LengthIndexFromSlots(int slots) const;  // 無ければ -1
    // degree 0〜6（ド〜シ）、octave 0〜kOctaves-1、lengthIndex 0〜LengthCount()-1
    bool PlayNote(int degree, int octave, int lengthIndex) const;
    static const wchar_t* DegreeName(int degree);  // L"ド" など
    std::string NoteName(int degree, int octave) const;  // "C4" など（ファイル名に使う）
    const std::wstring& Summary() const;  // デバッグ表示用の一行

    static const int kDegrees;
    static const int kOctaves;
private:
    int NoteIndex(int degree, int octave, int lengthIndex) const;  // 範囲外は -1

    int bgm_ = -1;
    std::vector<int> notes_;
    std::vector<int> lengthSlots_;
    int baseMidi_ = 60;
    std::wstring summary_;
};
