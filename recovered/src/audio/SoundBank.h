// 復元ヘッダー（2026-12-10）: Release ビルド 2026-11-22 の PDB から型情報を書き戻したもの。
// 引数名・既定値・inline 関数・コメントは PDB に残らないため失われています。// +N はメンバーのオフセット。
#pragma once
#include <string>
#include <vector>
#include "audio/BeatTypes.h"

class SoundBank {  // sizeof 96
public:
    bool Load(const BeatTiming&);
    void Release();
    void ApplyVolume();
    int BgmHandle() const;
    int LengthCount() const;
    int LengthSlots(int) const;
    int LengthIndexFromSlots(int) const;
    bool PlayNote(int, int, int) const;
    static const wchar_t* DegreeName(int);
    std::string NoteName(int, int) const;
    const std::wstring& Summary() const;

    static const int kDegrees;
    static const int kOctaves;
private:
    int NoteIndex(int, int, int) const;

    int bgm_;  // +0
    std::vector<int> notes_;  // +8
    std::vector<int> lengthSlots_;  // +32
    int baseMidi_;  // +56
    std::wstring summary_;  // +64
};
