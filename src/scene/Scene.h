// シーンの共通定義。宣言は recovered/src/scene/Scene.h に合わせている。
// 02_02 では SceneId と GameContext だけを置く。Scene クラスは 02_04 で追加する。
#pragma once
class Input;
class SceneManager;
class SoundBank;

enum class SceneId {
    None = 0,
    Title = 1,
    InGame = 2,
    Result = 3,
    Collection = 4,
};

// シーンから使う共有の情報。App が持つ。
struct GameContext {
    Input* input = nullptr;
    SceneManager* scenes = nullptr;
    SoundBank* sound = nullptr;
    int uiFont = -1;           // CreateFontToHandle のハンドル
    int screenW = 0;           // 内部画面の幅
    int screenH = 0;           // 内部画面の高さ
    bool quitRequested = false;
    double lastRunTime = 0.0;  // 直前のランの生存時間（リザルト用）
};
