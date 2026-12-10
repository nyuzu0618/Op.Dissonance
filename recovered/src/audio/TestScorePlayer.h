// 復元ヘッダー（2026-12-10）: Release ビルド 2026-11-22 の PDB から型情報を書き戻したもの。
// 引数名・既定値・inline 関数・コメントは PDB に残らないため失われています。// +N はメンバーのオフセット。
#pragma once
#include <string>
#include <vector>
#include "audio/BeatEvents.h"
#include "audio/SoundBank.h"

class TestScorePlayer {  // sizeof 80
public:
    struct Note {  // sizeof 20
    public:
        int bar;  // +0
        int slot;  // +4
        int degree;  // +8
        int octave;  // +12
        int lengthIndex;  // +16
    };
    bool Load(const std::string&, const SoundBank&);
    void Attach(BeatEvents&, const SoundBank&, double);
    void Detach(BeatEvents&);
    int NoteCount() const;
    int Bars() const;
    const std::wstring& LastPlayed() const;
    int SkippedCount() const;
    double MaxLateMs() const;
    void ResetStats();
private:
    void OnSlot(const BeatEvent&, const SoundBank&, double);

    std::vector<TestScorePlayer::Note> notes_;  // +0
    int bars_;  // +24
    int subscription_;  // +28
    std::wstring lastPlayed_;  // +32
    int skipped_;  // +64
    double maxLateMs_;  // +72
};
