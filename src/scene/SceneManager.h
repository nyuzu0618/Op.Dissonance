// シーンの切り替え。宣言は recovered/src/scene/SceneManager.h に合わせている。
// Request() で予約し、次のフレームの初めに App が ApplyPending() を呼んで切り替える。
#pragma once
#include <memory>
#include "scene/Scene.h"

class SceneManager {
public:
    explicit SceneManager(GameContext& ctx);
    void Request(SceneId id);
    void ApplyPending();
    void Update(float dt);
    void Draw();
    SceneId CurrentId() const;
    const wchar_t* CurrentName() const;
private:
    std::unique_ptr<Scene> Create(SceneId id);

    GameContext& ctx_;
    std::unique_ptr<Scene> current_;
    SceneId currentId_;
    SceneId pending_;
};
