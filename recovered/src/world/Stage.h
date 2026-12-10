// 復元ヘッダー（2026-12-10）: Release ビルド 2026-11-22 の PDB から型情報を書き戻したもの。
// 引数名・既定値・inline 関数・コメントは PDB に残らないため失われています。// +N はメンバーのオフセット。
#pragma once
#include <vector>
#include "core/DxInclude.h"
#include "world/ArtUtil.h"

class Stage {  // sizeof 128
public:
    void Configure(const IniFile&);
    bool LoadArt(const IniFile&);
    void Release();
    void Pulse(float);
    void Update(float);
    bool Clamp(float&, float&, float) const;
    void Draw(float, float);
    float HalfWidth() const;
    float HalfDepth() const;
    float PulseLevel() const;
private:
    int tilesX_;  // +0
    int tilesZ_;  // +4
    float tileSize_;  // +8
    float halfW_;  // +12
    float halfD_;  // +16
    ArtUtil::Rgb colorA_;  // +20
    ArtUtil::Rgb colorB_;  // +32
    ArtUtil::Rgb wallColor_;  // +44
    ArtUtil::Rgb wallTop_;  // +56
    float baseBright_;  // +68
    float pulseAmount_;  // +72
    float pulseDecay_;  // +76
    float pulseRadius_;  // +80
    float wallHeight_;  // +84
    float wallThickness_;  // +88
    int wallCulling_;  // +92
    int tile_;  // +96
    float pulse_;  // +100
    std::vector<VERTEX3D> verts_;  // +104
};
