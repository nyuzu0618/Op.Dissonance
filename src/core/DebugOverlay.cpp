#include "core/DebugOverlay.h"

#include <algorithm>

#include "core/DxInclude.h"
#include "core/Text.h"

namespace {

// ワイド文字列を DxLib（マルチバイト版）に渡す ANSI に変える。
std::string ToAnsi(const std::wstring& w)
{
    if (w.empty()) return {};
    const int n = WideCharToMultiByte(CP_ACP, 0, w.data(), static_cast<int>(w.size()), nullptr, 0, nullptr, nullptr);
    if (n <= 0) return {};
    std::string out(static_cast<size_t>(n), '\0');
    WideCharToMultiByte(CP_ACP, 0, w.data(), static_cast<int>(w.size()), out.data(), n, nullptr, nullptr);
    return out;
}

void DrawLine(int x, int y, const std::wstring& s, unsigned int color, int font)
{
    const std::string a = ToAnsi(s);
    if (a.empty()) return;
    if (font != -1) {
        DrawStringToHandle(x, y, a.c_str(), color, font);
    } else {
        DrawString(x, y, a.c_str(), color);
    }
}

int StringWidth(const std::wstring& s, int font)
{
    const std::string a = ToAnsi(s);
    const int len = static_cast<int>(a.size());
    return font != -1 ? GetDrawStringWidthToHandle(a.c_str(), len, font) : GetDrawStringWidth(a.c_str(), len);
}

// 実時間を「分:秒.1桁」にする。
std::wstring FormatReal(double seconds)
{
    const int minutes = static_cast<int>(seconds / 60.0);
    return Text::Format(L"%d:%04.1f", minutes, seconds - minutes * 60.0);
}

constexpr float kFpsInterval = 0.5f;  // FPS を数え直す間隔（秒）

}  // namespace

void DebugOverlay::BeginFrame(float dt)
{
    const float d = std::max(0.0f, dt);
    realElapsed_ += d;
    ++frameCount_;
    fpsTimer_ += d;
    if (fpsTimer_ >= kFpsInterval) {
        fps_ = static_cast<float>(frameCount_) / fpsTimer_;
        frameCount_ = 0;
        fpsTimer_ = 0.0f;
    }
    if (noticeTime_ > 0.0f) {
        noticeTime_ -= d;
        if (noticeTime_ <= 0.0f) {
            noticeTime_ = 0.0f;
            notice_.clear();
        }
    }
    entries_.clear();
}

void DebugOverlay::Draw(int fontHandle) const
{
    int screenW = 0;
    int screenH = 0;
    GetDrawScreenSize(&screenW, &screenH);
    const int size = fontHandle != -1 ? GetFontSizeToHandle(fontHandle) : GetFontSize();
    const int line = size + 2;
    const unsigned int white = GetColor(255, 255, 255);
    const unsigned int yellow = GetColor(255, 220, 80);
    const unsigned int gray = GetColor(170, 170, 170);

    if (visible_) {
        std::vector<std::wstring> lines;
        lines.reserve(entries_.size() + 1);
        lines.push_back(Text::Format(L"FPS %.1f   real %s", fps_, FormatReal(realElapsed_).c_str()));
        for (const auto& [name, value] : entries_) {
            lines.push_back(value.empty() ? name : name + L"  " + value);
        }

        int maxW = 0;
        for (const auto& s : lines) maxW = std::max(maxW, StringWidth(s, fontHandle));
        SetDrawBlendMode(DX_BLENDMODE_ALPHA, 160);
        DrawBox(0, 0, maxW + 8, static_cast<int>(lines.size()) * line + 6, GetColor(0, 0, 0), TRUE);
        DrawBox(0, screenH - line - 4, screenW, screenH, GetColor(0, 0, 0), TRUE);
        SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);

        int y = 3;
        for (const auto& s : lines) {
            DrawLine(4, y, s, white, fontHandle);
            y += line;
        }
        // 操作の案内（F2〜F4 は区分03 で足す）
        DrawLine(4, screenH - line - 2, L"[F1]表示  [F5]設定再読込  [Esc]終了", gray, fontHandle);
    }

    if (!notice_.empty()) {
        const int w = StringWidth(notice_, fontHandle);
        const int x = screenW - w - 6;
        const int y = 4;
        SetDrawBlendMode(DX_BLENDMODE_ALPHA, 160);
        DrawBox(x - 4, y - 2, screenW, y + line, GetColor(0, 0, 0), TRUE);
        SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
        DrawLine(x, y, notice_, yellow, fontHandle);
    }
}

void DebugOverlay::SetVisible(bool visible)
{
    visible_ = visible;
}

void DebugOverlay::Toggle()
{
    visible_ = !visible_;
}

bool DebugOverlay::Visible() const
{
    return visible_;
}

void DebugOverlay::Set(const std::wstring& name, bool value)
{
    Set(name, std::wstring(value ? L"on" : L"off"));
}

void DebugOverlay::Set(const std::wstring& name, double value)
{
    Set(name, Text::Format(L"%.3f", value));
}

void DebugOverlay::Set(const std::wstring& name, float value)
{
    Set(name, Text::Format(L"%.2f", value));
}

void DebugOverlay::Set(const std::wstring& name, int value)
{
    Set(name, Text::Format(L"%d", value));
}

void DebugOverlay::Set(const std::wstring& name, const std::wstring& value)
{
    for (auto& entry : entries_) {
        if (entry.first == name) {
            entry.second = value;
            return;
        }
    }
    entries_.emplace_back(name, value);
}

void DebugOverlay::Notify(const std::wstring& text, float seconds)
{
    notice_ = text;
    noticeTime_ = std::max(0.0f, seconds);
}

float DebugOverlay::Fps() const
{
    return fps_;
}

double DebugOverlay::RealElapsed() const
{
    return realElapsed_;
}

DebugOverlay& TheDebugOverlay()
{
    static DebugOverlay overlay;
    return overlay;
}
