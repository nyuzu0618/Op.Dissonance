// シーンの共通定義。宣言は recovered/src/scene/Scene.h に合わせている。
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

// シーンの基底。切り替えは SceneManager が行う（Enter → Update/Draw … → Exit）。
class Scene {
public:
    explicit Scene(GameContext& ctx) : ctx_(ctx) {}
    virtual ~Scene() = default;
    virtual void Enter() {}
    virtual void Exit() {}
    virtual void Update(float dt) { (void)dt; }
    virtual void Draw() {}
    virtual const wchar_t* Name() const { return L"Scene"; }
protected:
    GameContext& ctx_;
};
