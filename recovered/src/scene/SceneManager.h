// 復元ヘッダー（2026-12-10）: Release ビルド 2026-11-22 の PDB から型情報を書き戻したもの。
// 引数名・既定値・inline 関数・コメントは PDB に残らないため失われています。// +N はメンバーのオフセット。
#pragma once
#include <memory>
#include "scene/Scene.h"

class SceneManager {  // sizeof 24
public:
    SceneManager(GameContext&);
    void Request(SceneId);
    void ApplyPending();
    void Update(float);
    void Draw();
    SceneId CurrentId() const;
    const wchar_t* CurrentName() const;
private:
    std::unique_ptr<Scene> Create(SceneId);

    GameContext& ctx_;  // +0
    std::unique_ptr<Scene> current_;  // +8
    SceneId currentId_;  // +16
    SceneId pending_;  // +20
};
