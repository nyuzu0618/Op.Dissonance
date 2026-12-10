#include "scene/InGameScene.h"

#include "core/DxInclude.h"
#include "core/Input.h"
#include "core/Text.h"
#include "scene/SceneManager.h"
#include "scene/UiDraw.h"

void InGameScene::Enter()
{
    clock_.Reset();
}

void InGameScene::Exit()
{
    ctx_.lastRunTime = clock_.Time();
}

void InGameScene::Update(float dt)
{
    const Input& in = *ctx_.input;
    if (in.Pressed(Action::Pause)) clock_.SetPaused(!clock_.Paused());
    clock_.Tick(dt);
    if (in.Pressed(Action::Decide)) {
        ctx_.scenes->Request(SceneId::Result);  // 仮：リザルトへ
    }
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
    UiDraw::Text(ctx_, 8, ctx_.screenH - line - 4, L"決定：リザルトへ（仮）　P／START：一時停止", UiDraw::Gray());
}

const wchar_t* InGameScene::Name() const
{
    return L"InGame";
}
