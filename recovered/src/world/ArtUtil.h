// 復元ヘッダー（2026-12-10）: Release ビルド 2026-11-22 の PDB から型情報を書き戻したもの。
// 引数名・既定値・inline 関数・コメントは PDB に残らないため失われています。// +N はメンバーのオフセット。
#pragma once
#include "core/Config.h"

namespace ArtUtil {

struct Rgb {  // sizeof 12
public:
    int r;  // +0
    int g;  // +4
    int b;  // +8
};


Rgb ReadRgb(const IniFile& ini, const std::string& section, const std::string& key, Rgb fallback);

}  // namespace ArtUtil
