// 復元ヘッダー（2026-12-10）: Release ビルド 2026-11-22 の PDB から型情報を書き戻したもの。
// 引数名・既定値・inline 関数・コメントは PDB に残らないため失われています。// +N はメンバーのオフセット。
#pragma once
#include <vector>
#include "core/DxInclude.h"
#include "world/SpriteSheet.h"

class SpriteBatch {  // sizeof 64
public:
    struct Group {  // sizeof 32
    public:
        int handle;  // +0
        std::vector<VERTEX3D> verts;  // +8
    };
    void Configure(const IniFile&);
    void Begin(const VECTOR&);
    void Add(const SpriteSheet&, const VECTOR&, int, int, int, COLOR_U8);
    void Flush();
    int LastCount() const;
    int LastDrawCalls() const;
private:
    SpriteBatch::Group& GroupFor(int);

    std::vector<SpriteBatch::Group> groups_;  // +0
    int used_;  // +24
    VECTOR camPos_;  // +28
    int count_;  // +40
    int lastCount_;  // +44
    int lastCalls_;  // +48
    float depthBias_;  // +52
    int alphaRef_;  // +56
    float pixelOffset_;  // +60
};
