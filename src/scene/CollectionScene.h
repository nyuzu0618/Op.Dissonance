// 図鑑（未実装）。宣言は recovered/src/scene/CollectionScene.h に合わせている。
// キャンセル／決定でタイトルへ。
#pragma once
#include "scene/Scene.h"

class CollectionScene : public Scene {
public:
    using Scene::Scene;
    void Update(float dt) override;
    void Draw() override;
    const wchar_t* Name() const override;
};
