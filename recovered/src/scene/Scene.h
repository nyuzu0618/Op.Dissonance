// 復元ヘッダー（2026-12-10）: Release ビルド 2026-11-22 の PDB から型情報を書き戻したもの。
// 引数名・既定値・inline 関数・コメントは PDB に残らないため失われています。// +N はメンバーのオフセット。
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

struct GameContext {  // sizeof 48
public:
    Input* input;  // +0
    SceneManager* scenes;  // +8
    SoundBank* sound;  // +16
    int uiFont;  // +24
    int screenW;  // +28
    int screenH;  // +32
    bool quitRequested;  // +36
    double lastRunTime;  // +40
};

class Scene {  // sizeof 16
public:
    Scene(GameContext&);
    virtual ~Scene();
    virtual void Enter();
    virtual void Exit();
    virtual void Update(float);
    virtual void Draw();
    virtual const wchar_t* Name() const;
protected:
    GameContext& ctx_;  // +8
};
