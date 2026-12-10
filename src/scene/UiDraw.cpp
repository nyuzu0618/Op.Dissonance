#include "scene/UiDraw.h"

#include <cwchar>

#include "core/DxInclude.h"

namespace UiDraw {

std::string ToAnsi(const wchar_t* s)
{
    if (s == nullptr || *s == L'\0') return {};
    const int len = static_cast<int>(std::wcslen(s));
    const int n = WideCharToMultiByte(CP_ACP, 0, s, len, nullptr, 0, nullptr, nullptr);
    if (n <= 0) return {};
    std::string out(static_cast<size_t>(n), '\0');
    WideCharToMultiByte(CP_ACP, 0, s, len, out.data(), n, nullptr, nullptr);
    return out;
}

void Background(const GameContext& ctx, unsigned int color)
{
    DrawBox(0, 0, ctx.screenW, ctx.screenH, color, TRUE);
}

void Text(const GameContext& ctx, int x, int y, const wchar_t* s, unsigned int color)
{
    const std::string a = ToAnsi(s);
    if (a.empty()) return;
    if (ctx.uiFont != -1) {
        DrawStringToHandle(x, y, a.c_str(), color, ctx.uiFont);
    } else {
        DrawString(x, y, a.c_str(), color);
    }
}

void TextCentered(const GameContext& ctx, int y, const wchar_t* s, unsigned int color)
{
    Text(ctx, (ctx.screenW - TextWidth(ctx, s)) / 2, y, s, color);
}

int TextWidth(const GameContext& ctx, const wchar_t* s)
{
    const std::string a = ToAnsi(s);
    if (a.empty()) return 0;
    const int len = static_cast<int>(a.size());
    return ctx.uiFont != -1 ? GetDrawStringWidthToHandle(a.c_str(), len, ctx.uiFont)
                            : GetDrawStringWidth(a.c_str(), len);
}

int LineHeight(const GameContext& ctx)
{
    const int size = ctx.uiFont != -1 ? GetFontSizeToHandle(ctx.uiFont) : GetFontSize();
    return size + size / 2;
}

unsigned int White()     { return GetColor(255, 255, 255); }
unsigned int Gray()      { return GetColor(140, 140, 140); }
unsigned int Highlight() { return GetColor(255, 220, 80); }

}  // namespace UiDraw
