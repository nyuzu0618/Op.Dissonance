// タイトル。宣言は recovered/src/scene/TitleScene.h に合わせている。
// 「スタート」「図鑑（未実装）」を上下で選び、決定で移る。
#pragma once
#include "scene/Scene.h"

class TitleScene : public Scene {
public:
    using Scene::Scene;
    void Update(float dt) override;
    void Draw() override;
    const wchar_t* Name() const override;
private:
    int cursor_ = 0;
    float time_ = 0.0f;  // カーソルの点滅用
};
