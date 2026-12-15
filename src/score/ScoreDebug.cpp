#include "score/ScoreDebug.h"
#include "core/DxInclude.h"

namespace {

// ワイド文字列を DxLib のログに渡すマルチバイト（ANSI コードページ）に変える。
std::string ToAnsi(const std::wstring& w)
{
    if (w.empty()) return {};
    const int n = WideCharToMultiByte(CP_ACP, 0, w.c_str(), static_cast<int>(w.size()), nullptr, 0, nullptr, nullptr);
    std::string s(static_cast<size_t>(n), '\0');
    WideCharToMultiByte(CP_ACP, 0, w.c_str(), static_cast<int>(w.size()), s.data(), n, nullptr, nullptr);
    return s;
}

}  // namespace

namespace ScoreDebug {

ScoreRulesTest::Result RunRulesTestToLog()
{
    ScoreRulesTest::Result result = ScoreRulesTest::Run();
    for (const std::wstring& line : result.lines) {
        AppLogAdd("%s\n", ToAnsi(line).c_str());
    }
    return result;
}

}  // namespace ScoreDebug
