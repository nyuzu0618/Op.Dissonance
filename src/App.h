// アプリ全体：DxLib の初期化・終了とメインループ。
// 宣言は recovered/src/App.h に合わせている。
// まだ無いメンバー（SceneManager scenes_ / Input input_ / SoundBank sound_）は、
// それぞれのチケット（02_03 入力、02_04 シーン切り替え、音のチケット）で追加する。
#pragma once
#include "scene/Scene.h"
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
    LowResScreen screen_;
    bool dxInitialized_;
};
