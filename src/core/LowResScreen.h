// 低解像度の内部画面（例：640×360）。ここに描いてから、整数倍・ニアレストネイバーで
// 裏画面に拡大する。余りは黒帯にして中央に置く。
// 宣言は recovered/src/core/LowResScreen.h に合わせている。
#pragma once

class LowResScreen {
public:
    bool Create(int width, int height);
    void Release();
    // 描画先を内部画面にして消す。
    void BeginDraw();
    // 描画先を裏画面に戻し、targetW×targetH の中に整数倍で拡大して描く（ScreenFlip はしない）。
    void Present(int targetW, int targetH);
    int Width() const;
    int Height() const;
    int Handle() const;
    int Scale() const;    // 直近の Present での倍率
    int OffsetX() const;  // 直近の Present での左の黒帯の幅
    int OffsetY() const;  // 直近の Present での上の黒帯の高さ
private:
    int handle_ = -1;
    int width_ = 0;
    int height_ = 0;
    int scale_ = 1;
    int offsetX_ = 0;
    int offsetY_ = 0;
};
