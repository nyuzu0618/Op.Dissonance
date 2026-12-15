// 土台BGMの再生位置から「今どのマスか」を求める時計。フレーム数は使わない。
// 宣言は recovered/src/audio/BeatClock.h（11/22 ビルドの PDB から復元）に合わせている。
// BGM の再生・停止は呼ぶ側（InGameScene）が行う。この時計は位置を読むだけ。
#pragma once
#include <vector>
#include "audio/BeatTypes.h"

class BeatClock {
public:
    // offsetMs は [beat] offset_ms。再生位置に足す。
    void Configure(const BeatTiming& timing, double offsetMs);
    // bgmHandle は DxLib のサウンドハンドル（ループ再生するもの）。
    void Start(int bgmHandle);
    void Stop();
    // 一時停止中はマスが進まない（BGM 自体は呼ぶ側が止める）。
    void SetPaused(bool paused);
    bool Paused() const;
    bool Running() const;
    // 毎フレーム呼ぶ。NewSlots() を作り直す。
    void Update();
    const BeatTiming& Timing() const;
    double SongMs() const;        // 開始からの時刻（ループしても減らない。offset 込み）
    long long RawPosMs() const;   // DxLib が返した生の再生位置
    double BgmLengthMs() const;
    long long LoopCount() const;  // BGM がループした回数
    long long CurrentSlot() const;  // 通しのマス（0始まり）
    int SlotInBar() const;          // 小節内のマス（0始まり）
    long long Bar() const;          // 通しの小節（0始まり）
    double SlotStartMs(long long globalSlot) const;
    // 前回の Update から進んだマス（飛んだ分も含む。古い順）
    const std::vector<long long>& NewSlots() const;
    int MaxCatchUp() const;       // 1フレームで出たマスの最大数
    double LastPosStepMs() const; // 再生位置が最後に動いたときの幅（更新の粗さ）
    void ResetStats();
private:
    BeatTiming timing_;
    double offsetMs_ = 0.0;
    int bgm_ = -1;
    bool running_ = false;
    bool paused_ = false;
    double bgmLengthMs_ = 0.0;
    long long rawPosMs_ = 0;
    long long prevRawMs_ = 0;
    long long prevRealUs_ = 0;  // 再生位置が最後に動いたときの実時間（補間の基準）
    double songMs_ = 0.0;
    long long loopCount_ = 0;
    long long currentSlot_ = -1;
    long long lastEmittedSlot_ = -1;
    std::vector<long long> newSlots_;
    int maxCatchUp_ = 0;
    double lastStepMs_ = 0.0;
};
