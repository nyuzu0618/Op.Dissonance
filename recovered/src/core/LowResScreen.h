// 復元ヘッダー（2026-12-10）: Release ビルド 2026-11-22 の PDB から型情報を書き戻したもの。
// 引数名・既定値・inline 関数・コメントは PDB に残らないため失われています。// +N はメンバーのオフセット。
#pragma once

class LowResScreen {  // sizeof 24
public:
    bool Create(int, int);
    void Release();
    void BeginDraw();
    void Present(int, int);
    int Width() const;
    int Height() const;
    int Handle() const;
    int Scale() const;
    int OffsetX() const;
    int OffsetY() const;
private:
    int handle_;  // +0
    int width_;  // +4
    int height_;  // +8
    int scale_;  // +12
    int offsetX_;  // +16
    int offsetY_;  // +20
};
