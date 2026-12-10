// 復元ヘッダー（2026-12-10）: Release ビルド 2026-11-22 の PDB から型情報を書き戻したもの。
// 引数名・既定値・inline 関数・コメントは PDB に残らないため失われています。// +N はメンバーのオフセット。
#pragma once
#include "scene/Scene.h"
#include "scene/SceneManager.h"
#include "core/Input.h"
#include "core/LowResScreen.h"
#include "audio/SoundBank.h"

class App {  // sizeof 848
public:
    App();
    bool Init();
    void Run();
    void Shutdown();
private:
    void HandleSystemKeys();
    void CreateUiFont();
    void WaitNextFrame(long long&);

    GameContext ctx_;  // +0
    SceneManager scenes_;  // +48
    Input input_;  // +72
    LowResScreen screen_;  // +720
    SoundBank sound_;  // +744
    bool dxInitialized_;  // +840
};
