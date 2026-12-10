#include "scene/ResultScene.h"

#include "core/DxInclude.h"
#include "core/Input.h"
#include "core/Text.h"
#include "scene/SceneManager.h"
#include "scene/UiDraw.h"

void ResultScene::Update(float dt)
{
    (void)dt;
    if (ctx_.input->Pressed(Action::Decide)) {
        ctx_.scenes->Request(SceneId::Title);
    }
}

void ResultScene::Draw()
{
    UiDraw::Background(ctx_, GetColor(32, 16, 16));
    const int line = UiDraw::LineHeight(ctx_);
    UiDraw::TextCentered(ctx_, ctx_.screenH / 3, L"リザルト（仮）", UiDraw::White());
    UiDraw::TextCentered(ctx_, ctx_.screenH / 2,
                         Text::Format(L"生存時間　%.1f 秒", ctx_.lastRunTime).c_str(), UiDraw::White());
    UiDraw::TextCentered(ctx_, ctx_.screenH - line * 2, L"決定：タイトルへ", UiDraw::Gray());
}

const wchar_t* ResultScene::Name() const
{
    return L"Result";
}
