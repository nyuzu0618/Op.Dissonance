// 復元ヘッダー（2026-12-10）: Release ビルド 2026-11-22 の PDB から型情報を書き戻したもの。
// 引数名・既定値・inline 関数・コメントは PDB に残らないため失われています。// +N はメンバーのオフセット。
#pragma once
#include <string>
#include <string_view>

namespace Text {

std::wstring Format(const wchar_t* fmt, ...);
std::wstring Utf8ToWide(std::string_view s);

}  // namespace Text
