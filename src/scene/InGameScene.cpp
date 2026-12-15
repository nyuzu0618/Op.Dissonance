#include "scene/InGameScene.h"

#include <algorithm>
#include <cmath>

#include "audio/SoundBank.h"
#include "audio/TestScorePlayer.h"
#include "core/Config.h"
#include "core/DebugOverlay.h"
#include "core/DxInclude.h"
#include "core/Input.h"
#include "core/Paths.h"
#include "core/Text.h"
#include "score/ScoreDebug.h"
#include "scene/SceneManager.h"
#include "scene/UiDraw.h"

namespace {

// 処理落ちテストのキー（復元に無い。questions.md Q16 の仮の判断）
constexpr int kKeyLagTest = KEY_INPUT_F6;     // 毎フレーム止める ON/OFF
constexpr int kKeyStall = KEY_INPUT_F7;       // 1回だけ止める
constexpr int kKeyResetStats = KEY_INPUT_F8;  // 拍の統計をリセット

// GetSoundTotalTime は ms 単位の整数なので、丸めの差は許す
constexpr double kLoopLengthToleranceMs = 2.0;

// 【仮】テスト用の演奏（03_05）。区分05 で ScorePlayer（InGameScene のメンバー）に置き換えたら消す。
// 復元の InGameScene.h に無いメンバーなので、ヘッダーを変えずにここに置く。
TestScorePlayer g_testPlayer;

}  // namespace

void InGameScene::Enter()
{
    clock_.Reset();
    SetupBeat();
}

void InGameScene::Exit()
{
    ctx_.lastRunTime = clock_.Time();
    if (ctx_.sound) StopSoundMem(ctx_.sound->BgmHandle());
    beat_.Stop();
    g_testPlayer.Detach(events_);
    events_.Clear();
}

void InGameScene::SetupBeat()
{
    IniFile config;
    if (!config.Load(Paths::ConfigFile())) {
        AppLogAdd("[InGame] config.ini が読めません。拍は既定値で動かします\n");
    }
    fastForwardScale_ = config.GetFloat("debug", "fast_forward_scale", 4.0f);
    skipSeconds_ = config.GetFloat("debug", "skip_seconds", 60.0f);
    jumpTime_ = config.GetFloat("debug", "jump_time", 540.0f);
    lagSleepMs_ = std::max(0, config.GetInt("debug", "lag_sleep_ms", 50));
    stallMs_ = std::max(0, config.GetInt("debug", "stall_ms", 700));

    const BeatTiming timing = BeatTiming::FromConfig(config);
    beat_.Configure(timing, config.GetFloat("beat", "offset_ms", 0.0f));
    events_.Clear();
    events_.Configure(config, timing);
    ResetBeatStats();

    events_.Subscribe(BeatEventType::Slot, [this](const BeatEvent& ev) {
        lastLateMs_ = ev.lateMs;
        maxLateMs_ = std::max(maxLateMs_, ev.lateMs);
    });
    events_.Subscribe(BeatEventType::OnBeat, [this](const BeatEvent&) { ++onBeatCount_; });
    events_.Subscribe(BeatEventType::OffBeat, [this](const BeatEvent&) { ++offBeatCount_; });
    events_.Subscribe(BeatEventType::BarHead, [this](const BeatEvent&) { ++barHeadCount_; });

    if (ctx_.sound) {
        // 【仮】テスト用の演奏。読めなくても拍は動かす
        g_testPlayer.Load("test_score.csv", *ctx_.sound);
        g_testPlayer.Attach(events_, *ctx_.sound, config.GetFloat("beat", "skip_sound_late_ms", 200.0f));
    }

    const int bgm = ctx_.sound ? ctx_.sound->BgmHandle() : -1;
    if (bgm == -1) {
        AppLogAdd("[InGame] 土台BGMがありません。拍は動きません\n");
        return;
    }
    PlaySoundMem(bgm, DX_PLAYTYPE_LOOP, TRUE);
    beat_.Start(bgm);

    if (std::fabs(beat_.BgmLengthMs() - timing.LoopMs()) > kLoopLengthToleranceMs) {
        AppLogAdd("[BeatClock] 土台BGMの長さが BPM・マス数から求めたループ長と違います（BGM %.1fms、ループ %.1fms）\n",
                  beat_.BgmLengthMs(), timing.LoopMs());
    }
}

void InGameScene::SetPaused(bool paused)
{
    clock_.SetPaused(paused);
    beat_.SetPaused(paused);
    const int bgm = ctx_.sound ? ctx_.sound->BgmHandle() : -1;
    if (bgm == -1 || !beat_.Running()) return;
    if (paused) {
        StopSoundMem(bgm);
    } else {
        PlaySoundMem(bgm, DX_PLAYTYPE_LOOP, FALSE);  // 止めた位置から続ける
    }
}

void InGameScene::ResetBeatStats()
{
    onBeatCount_ = 0;
    offBeatCount_ = 0;
    barHeadCount_ = 0;
    lastLateMs_ = 0.0;
    maxLateMs_ = 0.0;
    beat_.ResetStats();
    g_testPlayer.ResetStats();
}

void InGameScene::Update(float dt)
{
    const Input& in = *ctx_.input;
    if (in.Pressed(Action::Pause)) SetPaused(!clock_.Paused());

    UpdateDebugTime();
    UpdateLagTest();

    // F9：配置ルールのテストを流し直す（04_03）
    if (in.KeyPressed(KEY_INPUT_F9)) {
        const ScoreRulesTest::Result result = ScoreDebug::RunRulesTestToLog();
        testPassed_ = result.passed;
        testFailed_ = result.failed;
        TheDebugOverlay().Notify(Text::Format(L"配置ルールのテスト：%d 件 OK / %d 件 NG（Log.txt）", testPassed_, testFailed_), 4.0f);
    }

    clock_.Tick(dt);
    beat_.Update();
    events_.Dispatch(beat_);

    SetDebugLines();

    if (in.Pressed(Action::Decide)) {
        ctx_.scenes->Request(SceneId::Result);  // 仮：リザルトへ
    }
}

// F2 早送り・F3 スキップ・F4 時刻ジャンプ。動かすのは GameClock だけで、BGM の位置は動かさない。
void InGameScene::UpdateDebugTime()
{
    const Input& in = *ctx_.input;
    DebugOverlay& overlay = TheDebugOverlay();
    if (in.KeyPressed(KEY_INPUT_F2)) {
        clock_.SetScale(clock_.Scale() == 1.0f ? fastForwardScale_ : 1.0f);
        overlay.Notify(Text::Format(L"時間倍率 x%.1f", clock_.Scale()), 2.0f);
    }
    if (in.KeyPressed(KEY_INPUT_F3)) {
        clock_.Skip(skipSeconds_);
        overlay.Notify(Text::Format(L"%.0f 秒スキップ", skipSeconds_), 2.0f);
    }
    if (in.KeyPressed(KEY_INPUT_F4)) {
        clock_.JumpTo(jumpTime_);
        overlay.Notify(Text::Format(L"%.0f 秒へジャンプ", jumpTime_), 2.0f);
    }
}

// 処理落ちテスト。止めても BeatClock は BGM の再生位置で追いつくので、マスは飛ばずに全部出る。
void InGameScene::UpdateLagTest()
{
    const Input& in = *ctx_.input;
    DebugOverlay& overlay = TheDebugOverlay();
    if (in.KeyPressed(kKeyLagTest)) {
        lagTest_ = !lagTest_;
        overlay.Notify(lagTest_ ? Text::Format(L"処理落ちテスト ON（毎フレーム %dms 停止）", lagSleepMs_)
                                : std::wstring(L"処理落ちテスト OFF"),
                       2.0f);
    }
    if (in.KeyPressed(kKeyResetStats)) {
        ResetBeatStats();
        overlay.Notify(L"拍の統計をリセット", 2.0f);
    }
    if (in.KeyPressed(kKeyStall)) {
        overlay.Notify(Text::Format(L"%dms 停止", stallMs_), 2.0f);
        Sleep(static_cast<DWORD>(stallMs_));
    }
    if (lagTest_ && lagSleepMs_ > 0) {
        Sleep(static_cast<DWORD>(lagSleepMs_));
    }
}

void InGameScene::SetDebugLines()
{
    DebugOverlay& overlay = TheDebugOverlay();
    if (!overlay.Visible()) return;
    overlay.Set(L"time scale", clock_.Scale());
    overlay.Set(L"run time", clock_.Time());
    overlay.Set(L"paused", clock_.Paused());
    overlay.Set(L"bgm pos", Text::Format(L"%lldms / %.1fms  loop %lld  step %.1fms",
                                         beat_.RawPosMs(), beat_.BgmLengthMs(), beat_.LoopCount(),
                                         beat_.LastPosStepMs()));
    overlay.Set(L"slot", Text::Format(L"%d / bar %lld  (global %lld)",
                                      beat_.SlotInBar() + 1, beat_.Bar(), beat_.CurrentSlot()));
    overlay.Set(L"catch up", Text::Format(L"now %d  max %d",
                                          static_cast<int>(beat_.NewSlots().size()), beat_.MaxCatchUp()));
    overlay.Set(L"late", Text::Format(L"last %.1fms  max %.1fms", lastLateMs_, maxLateMs_));
    overlay.Set(L"events", Text::Format(L"on %d  off %d  bar %d", onBeatCount_, offBeatCount_, barHeadCount_));
    overlay.Set(L"test score", Text::Format(L"played %d  last[%s]  skipped %d  (%d notes / %d bar)",
                                            g_testPlayer.PlayedCount(), g_testPlayer.LastPlayed().c_str(),
                                            g_testPlayer.SkippedCount(), g_testPlayer.NoteCount(),
                                            g_testPlayer.Bars()));
    overlay.Set(L"lag test", lagTest_);
    overlay.Set(L"rule test", testPassed_ < 0 ? std::wstring(L"F9 で実行")
                                                : Text::Format(L"OK %d  NG %d", testPassed_, testFailed_));
}

void InGameScene::Draw()
{
    UiDraw::Background(ctx_, GetColor(24, 32, 24));
    const int line = UiDraw::LineHeight(ctx_);
    UiDraw::Text(ctx_, 8, 8, L"インゲーム（仮）", UiDraw::White());
    UiDraw::Text(ctx_, 8, 8 + line, Text::Format(L"time %.1f", clock_.Time()).c_str(), UiDraw::White());
    if (clock_.Paused()) {
        UiDraw::TextCentered(ctx_, ctx_.screenH / 2, L"一時停止", UiDraw::Highlight());
    }
    UiDraw::Text(ctx_, 8, ctx_.screenH - line * 2 - 4,
                 Text::Format(L"F2 早送り　F3 スキップ　F4 ジャンプ　F6 処理落ち　F7 %dms 停止　F8 拍の統計リセット　F9 ルールのテスト", stallMs_).c_str(),
                 UiDraw::Gray());
    UiDraw::Text(ctx_, 8, ctx_.screenH - line - 4, L"決定：リザルトへ（仮）　P／START：一時停止", UiDraw::Gray());
}

const wchar_t* InGameScene::Name() const
{
    return L"InGame";
}
