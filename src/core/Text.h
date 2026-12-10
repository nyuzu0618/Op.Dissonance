// 文字列の整形と UTF-8 → ワイド文字の変換。
// 宣言は recovered/src/core/Text.h に合わせている。
#pragma once
#include <string>
#include <string_view>

namespace Text {

// swprintf と同じ書式で std::wstring を作る。
std::wstring Format(const wchar_t* fmt, ...);
// UTF-8（ini・CSV の文字列）をワイド文字（UTF-16）に変換する。不正な列は U+FFFD になる。
std::wstring Utf8ToWide(std::string_view s);

}  // namespace Text
