// 復元ヘッダー（2026-12-10）: Release ビルド 2026-11-22 の PDB から型情報を書き戻したもの。
// 引数名・既定値・inline 関数・コメントは PDB に残らないため失われています。// +N はメンバーのオフセット。
#pragma once
#include "world/ArtUtil.h"

class Hud {  // sizeof 92
public:
    void Configure(const IniFile&);
    void Update(int, int, float);
    void Draw(int, int, int) const;
private:
    int x_;  // +0
    int y_;  // +4
    int w_;  // +8
    int h_;  // +12
    bool showNumber_;  // +16
    float trailSpeed_;  // +20
    ArtUtil::Rgb colFrame_;  // +24
    ArtUtil::Rgb colBack_;  // +36
    ArtUtil::Rgb colFill_;  // +48
    ArtUtil::Rgb colLow_;  // +60
    ArtUtil::Rgb colTrail_;  // +72
    float lowRatio_;  // +84
    float trail_;  // +88
};
