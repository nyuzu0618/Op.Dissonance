// エントリーポイント。中身は App にある。
#include "App.h"
#include "core/DxInclude.h"

int WINAPI WinMain(_In_ HINSTANCE, _In_opt_ HINSTANCE, _In_ LPSTR, _In_ int)
{
    App app;
    if (!app.Init()) {
        app.Shutdown();
        return -1;
    }
    app.Run();
    app.Shutdown();
    return 0;
}
