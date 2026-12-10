#include "App.h"

#include <algorithm>
#include <filesystem>
#include <string>
#include <system_error>

#include "core/Config.h"
#include "core/DxInclude.h"
#include "core/Paths.h"
#include "core/Text.h"

namespace {

// config.ini から読んだ、App が使う設定。
struct AppSettings {
    int fps = 60;
    bool vsync = false;
    bool escQuit = true;
    std::string fontName = "MS Gothic";
    int fontSize = 12;
};
AppSettings g_settings;

// UTF-8（config.ini の文字列）を DxLib に渡すマルチバイト（ANSI コードページ）に変える。
std::string Utf8ToAnsi(const std::string& s)
{
    const std::wstring w = Text::Utf8ToWide(s);
    if (w.empty()) return {};
    const int n = WideCharToMultiByte(CP_ACP, 0, w.data(), static_cast<int>(w.size()), nullptr, 0, nullptr, nullptr);
    if (n <= 0) return {};
    std::string out(static_cast<size_t>(n), '\0');
    WideCharToMultiByte(CP_ACP, 0, w.data(), static_cast<int>(w.size()), out.data(), n, nullptr, nullptr);
    return out;
}

std::string PathToAnsi(const std::filesystem::path& p)
{
    try {
        return p.string();
    } catch (...) {
        return {};
    }
}

void ShowError(const wchar_t* message)
{
    MessageBoxW(nullptr, message, L"Op.Dissonance", MB_OK | MB_ICONERROR);
}

}  // namespace

App::App()
    : dxInitialized_(false)
{
}

bool App::Init()
{
    if (!Paths::Init()) {
        ShowError(L"data/config.ini が見つかりません。");
        return false;
    }
    IniFile config;
    if (!config.Load(Paths::ConfigFile())) {
        ShowError(L"data/config.ini が見つかりません。");
        return false;
    }

    // ---- ログ（DxLib の Log.txt を log/ に出す）
    const bool logEnable = config.GetBool("system", "log_enable", true);
    SetOutApplicationLogValidFlag(logEnable ? TRUE : FALSE);
    if (logEnable) {
        const std::filesystem::path logDir = Paths::Root() / config.GetString("system", "log_dir", "log");
        std::error_code ec;
        std::filesystem::create_directories(logDir, ec);
        const std::string dir = PathToAnsi(logDir);
        if (!dir.empty()) SetApplicationLogSaveDirectory(dir.c_str());
    }

    // ---- ウィンドウ
    const int windowW = std::max(1, config.GetInt("window", "width", 1920));
    const int windowH = std::max(1, config.GetInt("window", "height", 1080));
    const bool resizable = config.GetBool("window", "resizable", true);
    g_settings.vsync = config.GetBool("system", "vsync", false);
    g_settings.fps = config.GetInt("system", "fps", 60);
    g_settings.escQuit = config.GetBool("debug", "esc_quit", true);
    g_settings.fontName = config.GetString("ui", "font_name", "MS Gothic");
    g_settings.fontSize = config.GetInt("ui", "font_size", 12);
    const std::string title = Utf8ToAnsi(config.GetString("title", "window", "Op.Dissonance"));

    ChangeWindowMode(TRUE);
    SetGraphMode(windowW, windowH, 32);
    // 大きさを変えたときは DxLib が裏画面全体を引き伸ばす（questions.md Q7 の仮の判断）
    SetWindowSizeChangeEnableFlag(resizable ? TRUE : FALSE, TRUE);
    SetMainWindowText(title.c_str());
    SetWaitVSyncFlag(g_settings.vsync ? TRUE : FALSE);
    SetAlwaysRunFlag(config.GetBool("system", "run_in_background", true) ? TRUE : FALSE);
    SetBackgroundColor(0, 0, 0);

    if (DxLib_Init() == -1) {
        ShowError(L"DxLib の初期化に失敗しました（log/Log.txt を確認）。");
        return false;
    }
    dxInitialized_ = true;
    SetDrawScreen(DX_SCREEN_BACK);

    // ---- 内部画面
    const int internalW = config.GetInt("screen", "internal_width", 640);
    const int internalH = config.GetInt("screen", "internal_height", 360);
    if (!screen_.Create(internalW, internalH)) {
        AppLogAdd("内部画面を作れませんでした（%d x %d）\n", internalW, internalH);
        ShowError(L"内部画面を作れませんでした（log/Log.txt を確認）。");
        return false;
    }
    ctx_.screenW = screen_.Width();
    ctx_.screenH = screen_.Height();

    CreateUiFont();

    AppLogAdd("App::Init 完了：ウィンドウ %d x %d、内部画面 %d x %d、fps %d、vsync %d\n",
              windowW, windowH, internalW, internalH, g_settings.fps, g_settings.vsync ? 1 : 0);
    return true;
}

void App::Run()
{
    long long prev = GetNowHiPerformanceCount();
    long long next = prev;

    while (!ctx_.quitRequested && ProcessMessage() == 0) {
        const long long now = GetNowHiPerformanceCount();
        // 長い停止（ウィンドウのドラッグなど）で時間が飛びすぎないように上限を付ける
        const float dt = std::min(static_cast<float>(now - prev) / 1000000.0f, 0.1f);
        prev = now;
        (void)dt;  // シーンの Update に渡す（02_04）

        HandleSystemKeys();

        screen_.BeginDraw();
        // 仮の描画（02_04 でシーンの Draw に置き換える）
        DrawBox(0, 0, screen_.Width(), screen_.Height(), GetColor(64, 64, 64), FALSE);
        DrawStringToHandle(8, 8, "Op.Dissonance (ESC to quit)", GetColor(255, 255, 255), ctx_.uiFont);

        int backW = 0;
        int backH = 0;
        int depth = 0;
        GetScreenState(&backW, &backH, &depth);  // 裏画面（SetGraphMode）の大きさ
        screen_.Present(backW, backH);
        ScreenFlip();

        WaitNextFrame(next);
    }
}

void App::Shutdown()
{
    screen_.Release();
    if (ctx_.uiFont != -1) {
        DeleteFontToHandle(ctx_.uiFont);
        ctx_.uiFont = -1;
    }
    if (dxInitialized_) {
        AppLogAdd("App::Shutdown\n");
        DxLib_End();
        dxInitialized_ = false;
    }
}

void App::HandleSystemKeys()
{
    // 入力クラスは 02_03 で作る。それまでは直接キーを見る。
    if (g_settings.escQuit && CheckHitKey(KEY_INPUT_ESCAPE) != 0) {
        ctx_.quitRequested = true;
    }
}

void App::CreateUiFont()
{
    const std::string name = Utf8ToAnsi(g_settings.fontName);
    ctx_.uiFont = CreateFontToHandle(name.empty() ? nullptr : name.c_str(),
                                     std::max(1, g_settings.fontSize), -1, DX_FONTTYPE_NORMAL);
    if (ctx_.uiFont == -1) {
        AppLogAdd("UI フォントを作れませんでした（%s）。既定のフォントを使います\n", name.c_str());
        ctx_.uiFont = CreateFontToHandle(nullptr, std::max(1, g_settings.fontSize), -1, DX_FONTTYPE_NORMAL);
    }
}

void App::WaitNextFrame(long long& next)
{
    // vsync のときは ScreenFlip が待つので、ここでは待たない
    if (g_settings.vsync || g_settings.fps <= 0) {
        next = GetNowHiPerformanceCount();
        return;
    }
    const long long frame = 1000000LL / g_settings.fps;
    next += frame;

    long long now = GetNowHiPerformanceCount();
    if (now - next > frame * 4) {
        // 大きく遅れたら追いつこうとせず、今から数え直す
        next = now;
        return;
    }
    // 2ms より長く残っていれば Sleep し、最後は細かく待つ
    while (next - now > 2000) {
        WaitTimer(1);
        now = GetNowHiPerformanceCount();
    }
    while (now < next) {
        now = GetNowHiPerformanceCount();
    }
}
