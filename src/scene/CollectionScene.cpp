#include "scene/CollectionScene.h"

#include "core/DxInclude.h"
#include "core/Input.h"
#include "scene/SceneManager.h"
#include "scene/UiDraw.h"

void CollectionScene::Update(float dt)
{
    (void)dt;
    const Input& in = *ctx_.input;
    if (in.Pressed(Action::Cancel) || in.Pressed(Action::Decide)) {
        ctx_.scenes->Request(SceneId::Title);
    }
}

void CollectionScene::Draw()
{
    UiDraw::Background(ctx_, GetColor(16, 24, 32));
    const int line = UiDraw::LineHeight(ctx_);
    UiDraw::TextCentered(ctx_, ctx_.screenH / 3, L"図鑑（未実装）", UiDraw::White());
    UiDraw::TextCentered(ctx_, ctx_.screenH - line * 2, L"キャンセル／決定：タイトルへ", UiDraw::Gray());
}

const wchar_t* CollectionScene::Name() const
{
    return L"Collection";
}
