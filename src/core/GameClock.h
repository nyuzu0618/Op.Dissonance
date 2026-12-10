// ゲーム内の時刻。一時停止・時間倍率・スキップ・ジャンプ（デバッグ用）に対応する。
// 宣言は recovered/src/core/GameClock.h に合わせている（中身は inline）。
#pragma once

class GameClock {
public:
    void Reset()
    {
        time_ = 0.0;
        delta_ = 0.0f;
    }

    // 実時間 dt 秒ぶん進める。一時停止中は進まず Delta() は 0。
    void Tick(float dt)
    {
        if (paused_ || dt <= 0.0f) {
            delta_ = 0.0f;
            return;
        }
        delta_ = dt * scale_;
        time_ += delta_;
    }

    double Time() const { return time_; }
    float Delta() const { return delta_; }

    void SetPaused(bool paused) { paused_ = paused; }
    bool Paused() const { return paused_; }

    void SetScale(float scale) { scale_ = scale > 0.0f ? scale : 0.0f; }
    float Scale() const { return scale_; }

    void Skip(double seconds) { time_ += seconds; }
    void JumpTo(double time) { time_ = time < 0.0 ? 0.0 : time; }

private:
    double time_ = 0.0;
    float delta_ = 0.0f;
    float scale_ = 1.0f;
    bool paused_ = false;
};
