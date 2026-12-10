#include "core/Text.h"

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>

#include <cstdarg>
#include <cwchar>
#include <vector>

namespace Text {

std::wstring Format(const wchar_t* fmt, ...)
{
    if (!fmt) return {};

    va_list args;
    va_start(args, fmt);
    va_list copy;
    va_copy(copy, args);
    const int len = _vscwprintf(fmt, copy);
    va_end(copy);

    std::wstring out;
    if (len > 0) {
        std::vector<wchar_t> buf(static_cast<size_t>(len) + 1);
        std::vswprintf(buf.data(), buf.size(), fmt, args);
        out.assign(buf.data(), static_cast<size_t>(len));
    }
    va_end(args);
    return out;
}

std::wstring Utf8ToWide(std::string_view s)
{
    if (s.empty()) return {};
    const int n = MultiByteToWideChar(CP_UTF8, 0, s.data(), static_cast<int>(s.size()), nullptr, 0);
    if (n <= 0) return {};
    std::wstring out(static_cast<size_t>(n), L'\0');
    MultiByteToWideChar(CP_UTF8, 0, s.data(), static_cast<int>(s.size()), out.data(), n);
    return out;
}

}  // namespace Text
