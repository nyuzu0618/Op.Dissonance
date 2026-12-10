// リザルト。宣言は recovered/src/scene/ResultScene.h に合わせている。
// 「リザルト（仮）」と生存時間（GameContext::lastRunTime）を表示し、決定でタイトルへ。
#pragma once
#include "scene/Scene.h"

class ResultScene : public Scene {
public:
    using Scene::Scene;
    void Update(float dt) override;
    void Draw() override;
    const wchar_t* Name() const override;
};
