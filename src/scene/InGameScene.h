// インゲーム。宣言は recovered/src/scene/InGameScene.h に合わせている。
// 区分03：土台BGMをループ再生して拍を動かす。デバッグ時間（F2〜F4）と処理落ちテストもここ。
// 楽譜・ワールド・プレイヤーなどのメンバーは区分04 以降で足す。
#pragma once
#include "scene/Scene.h"
#include "core/GameClock.h"
#include "audio/BeatClock.h"
#include "audio/BeatEvents.h"

class InGameScene : public Scene {
public:
    using Scene::Scene;
    void Enter() override;
    void Exit() override;
    void Update(float dt) override;
    void Draw() override;
    const wchar_t* Name() const override;
private:
    void UpdateDebugTime();
    void UpdateLagTest();
    void SetupBeat();
    void SetPaused(bool paused);  // GameClock・BeatClock・土台BGM をまとめて止める／動かす
    void ResetBeatStats();
    void SetDebugLines();

    GameClock clock_;
    BeatClock beat_;
    BeatEvents events_;
    int onBeatCount_ = 0;
    int offBeatCount_ = 0;
    int barHeadCount_ = 0;
    double lastLateMs_ = 0.0;
    double maxLateMs_ = 0.0;
    bool lagTest_ = false;
    int testPassed_ = -1;  // 配置ルールのテスト（F9）の OK 数。-1 はまだ流していない
    int testFailed_ = 0;

    // config.ini [debug] から読む値（復元の宣言には無い。SetupBeat で読む）
    float fastForwardScale_ = 4.0f;
    double skipSeconds_ = 60.0;
    double jumpTime_ = 540.0;
    int lagSleepMs_ = 50;
    int stallMs_ = 700;
};
