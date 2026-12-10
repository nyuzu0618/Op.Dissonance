// 復元ヘッダー（2026-12-10）: Release ビルド 2026-11-22 の PDB から型情報を書き戻したもの。
// 引数名・既定値・inline 関数・コメントは PDB に残らないため失われています。// +N はメンバーのオフセット。
#pragma once
#include <string>
#include "core/Config.h"

struct SpriteSheet {  // sizeof 36
public:
    bool Valid() const;
    void Release();

    int handle;  // +0
    int texW;  // +4
    int texH;  // +8
    int cellW;  // +12
    int cellH;  // +16
    int cols;  // +20
    int rows;  // +24
    int anchorX;  // +28
    int anchorY;  // +32
};

namespace SpriteSheetLoader {

bool LoadCharacter(const IniFile& ini, const std::string& section, SpriteSheet& out);  // 画像が無ければ仮のドット絵を生成
int  LoadGroundTile(const IniFile& ini);  // 床タイル（無ければ生成）。DxLib のグラフィックハンドルを返す

}  // namespace SpriteSheetLoader
