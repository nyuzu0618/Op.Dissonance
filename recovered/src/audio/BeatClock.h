// 復元ヘッダー（2026-12-10）: Release ビルド 2026-11-22 の PDB から型情報を書き戻したもの。
// 引数名・既定値・inline 関数・コメントは PDB に残らないため失われています。// +N はメンバーのオフセット。
#pragma once
#include <vector>
#include "audio/BeatTypes.h"

class BeatClock {  // sizeof 144
public:
    void Configure(const BeatTiming&, double);
    void Start(int);
    void Stop();
    void SetPaused(bool);
    bool Paused() const;
    bool Running() const;
    void Update();
    const BeatTiming& Timing() const;
    double SongMs() const;
    long long RawPosMs() const;
    double BgmLengthMs() const;
    long long LoopCount() const;
    long long CurrentSlot() const;
    int SlotInBar() const;
    long long Bar() const;
    double SlotStartMs(long long) const;
    const std::vector<long long>& NewSlots() const;
    int MaxCatchUp() const;
    double LastPosStepMs() const;
    void ResetStats();
private:
    BeatTiming timing_;  // +0
    double offsetMs_;  // +24
    int bgm_;  // +32
    bool running_;  // +36
    bool paused_;  // +37
    double bgmLengthMs_;  // +40
    long long rawPosMs_;  // +48
    long long prevRawMs_;  // +56
    long long prevRealUs_;  // +64
    double songMs_;  // +72
    long long loopCount_;  // +80
    long long currentSlot_;  // +88
    long long lastEmittedSlot_;  // +96
    std::vector<long long> newSlots_;  // +104
    int maxCatchUp_;  // +128
    double lastStepMs_;  // +136
};
