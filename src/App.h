// アプリ全体：DxLib の初期化・終了とメインループ。
// 宣言は recovered/src/App.h に合わせている。
#pragma once
#include "audio/SoundBank.h"
#include "scene/Scene.h"
#include "scene/SceneManager.h"
#include "core/Input.h"
#include "core/LowResScreen.h"

class App {
public:
    App();
    bool Init();
    void Run();
    void Shutdown();
private:
    void HandleSystemKeys();
    void CreateUiFont();
    // next（マイクロ秒）まで待ち、次のフレームの予定時刻に進める。
    void WaitNextFrame(long long& next);

    GameContext ctx_;
    SceneManager scenes_;  // ctx_ より後に置く（ctx_ を参照するため）
    Input input_;
    LowResScreen screen_;
    SoundBank sound_;
    bool dxInitialized_;
};
