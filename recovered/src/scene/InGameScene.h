// 復元ヘッダー（2026-12-10）: Release ビルド 2026-11-22 の PDB から型情報を書き戻したもの。
// 引数名・既定値・inline 関数・コメントは PDB に残らないため失われています。// +N はメンバーのオフセット。
#pragma once
#include <random>
#include "scene/Scene.h"
#include "core/GameClock.h"
#include "audio/BeatClock.h"
#include "audio/BeatEvents.h"
#include "score/ScorePlayer.h"
#include "score/ScoreView.h"
#include "score/ScoreRules.h"
#include "world/QuarterCamera.h"
#include "world/Stage.h"
#include "world/SpriteBatch.h"
#include "world/SpriteSheet.h"
#include "game/Player.h"
#include "game/Hud.h"

class InGameScene : public Scene {  // sizeof 6304
public:
    virtual void Enter() override;
    virtual void Exit() override;
    virtual void Update(float) override;
    virtual void Draw() override;
    virtual const wchar_t* Name() const override;
private:
    void UpdateDebugTime();
    void UpdateLagTest();
    void UpdateScoreDebug();
    void UpdateWorldDebug();
    void SetupBeat();
    void SetupWorld(bool);
    Score LoadInitialScore();
    void Draw3D();
    void DrawHudText();

    GameClock clock_;  // +16
    BeatClock beat_;  // +40
    BeatEvents events_;  // +184
    ScorePlayer scorePlayer_;  // +280
    ScoreView view_;  // +512
    ScoreRuleSettings rules_;  // +776
    QuarterCamera camera_;  // +816
    Stage stage_;  // +864
    SpriteBatch batch_;  // +992
    SpriteSheet playerSheet_;  // +1056
    Player player_;  // +1092
    Hud hud_;  // +1156
    bool showcase_;  // +1248
    float showcaseTime_;  // +1252
    int onBeatCount_;  // +1256
    int offBeatCount_;  // +1260
    int barHeadCount_;  // +1264
    double lastLateMs_;  // +1272
    double maxLateMs_;  // +1280
    bool lagTest_;  // +1288
    std::mt19937 rng_;  // +1292
    int testPassed_;  // +6292
    int testFailed_;  // +6296
};
