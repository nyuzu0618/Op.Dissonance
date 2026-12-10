#include "core/LowResScreen.h"

#include <algorithm>

#include "core/DxInclude.h"

bool LowResScreen::Create(int width, int height)
{
    Release();
    if (width <= 0 || height <= 0) return false;
    handle_ = MakeScreen(width, height, FALSE);
    if (handle_ == -1) return false;
    width_ = width;
    height_ = height;
    return true;
}

void LowResScreen::Release()
{
    if (handle_ != -1) {
        DeleteGraph(handle_);
        handle_ = -1;
    }
    width_ = height_ = 0;
}

void LowResScreen::BeginDraw()
{
    SetDrawScreen(handle_);
    ClearDrawScreen();
}

void LowResScreen::Present(int targetW, int targetH)
{
    SetDrawScreen(DX_SCREEN_BACK);
    SetBackgroundColor(0, 0, 0);
    ClearDrawScreen();
    if (handle_ == -1) return;

    scale_ = std::max(1, std::min(targetW / width_, targetH / height_));
    const int w = width_ * scale_;
    const int h = height_ * scale_;
    offsetX_ = (targetW - w) / 2;
    offsetY_ = (targetH - h) / 2;

    const int prevMode = GetDrawMode();
    SetDrawMode(DX_DRAWMODE_NEAREST);
    DrawExtendGraph(offsetX_, offsetY_, offsetX_ + w, offsetY_ + h, handle_, FALSE);
    SetDrawMode(prevMode);
}

int LowResScreen::Width() const { return width_; }
int LowResScreen::Height() const { return height_; }
int LowResScreen::Handle() const { return handle_; }
int LowResScreen::Scale() const { return scale_; }
int LowResScreen::OffsetX() const { return offsetX_; }
int LowResScreen::OffsetY() const { return offsetY_; }
