#include "scene/TitleScene.h"

#include "core/DxInclude.h"
#include "core/Input.h"
#include "scene/SceneManager.h"
#include "scene/UiDraw.h"

namespace {
constexpr int kItemCount = 2;
const wchar_t* const kItems[kItemCount] = {L"スタート", L"図鑑（未実装）"};
}  // namespace

void TitleScene::Update(float dt)
{
    time_ += dt;
    const Input& in = *ctx_.input;
    if (in.Repeat(Action::Up)) cursor_ = (cursor_ + kItemCount - 1) % kItemCount;
    if (in.Repeat(Action::Down)) cursor_ = (cursor_ + 1) % kItemCount;
    if (in.Pressed(Action::Decide)) {
        ctx_.scenes->Request(cursor_ == 0 ? SceneId::InGame : SceneId::Collection);
    }
}

void TitleScene::Draw()
{
    UiDraw::Background(ctx_, GetColor(16, 16, 32));
    const int line = UiDraw::LineHeight(ctx_);
    UiDraw::TextCentered(ctx_, ctx_.screenH / 3, L"Op.Dissonance", UiDraw::White());

    const int top = ctx_.screenH / 2;
    const bool blink = static_cast<int>(time_ * 2.0f) % 2 == 0;
    for (int i = 0; i < kItemCount; ++i) {
        const bool selected = i == cursor_;
        const int y = top + line * i;
        UiDraw::TextCentered(ctx_, y, kItems[i], selected ? UiDraw::Highlight() : UiDraw::Gray());
        if (selected && blink) {
            const int x = (ctx_.screenW - UiDraw::TextWidth(ctx_, kItems[i])) / 2 - UiDraw::TextWidth(ctx_, L"＞ ");
            UiDraw::Text(ctx_, x, y, L"＞", UiDraw::Highlight());
        }
    }
}

const wchar_t* TitleScene::Name() const
{
    return L"Title";
}
