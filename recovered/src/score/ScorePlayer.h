// 復元ヘッダー（2026-12-10）: Release ビルド 2026-11-22 の PDB から型情報を書き戻したもの。
// 引数名・既定値・inline 関数・コメントは PDB に残らないため失われています。// +N はメンバーのオフセット。
#pragma once
#include <optional>
#include <string>
#include <unordered_map>
#include "score/Score.h"
#include "audio/BeatEvents.h"
#include "audio/SoundBank.h"

class ScorePlayer {  // sizeof 232
public:
    void Attach(BeatEvents&, const SoundBank&, double);
    void Detach(BeatEvents&);
    void SetScore(const Score&);
    void ScheduleScore(const Score&);
    bool HasPending() const;
    const Score* Pending() const;
    const Score& Current() const;
    int PlayingBar() const;
    double LastStartMs(int) const;
    const std::wstring& LastPlayed() const;
    int SkippedCount() const;
    int PlayedCount() const;
    int SwapCount() const;
    double MaxLateMs() const;
    void ResetStats();
private:
    void OnSlot(const BeatEvent&);

    Score current_;  // +0
    std::optional<Score> pending_;  // +40
    const SoundBank* bank_;  // +88
    double skipSoundLateMs_;  // +96
    int subscription_;  // +104
    int playingBar_;  // +108
    std::unordered_map<int,double> lastStartMs_;  // +112
    std::wstring lastPlayed_;  // +176
    int skipped_;  // +208
    int played_;  // +212
    int swaps_;  // +216
    double maxLateMs_;  // +224
};
