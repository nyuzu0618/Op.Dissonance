// インゲーム。宣言は recovered/src/scene/InGameScene.h に合わせている。
// 区分02 では空の画面：経過時間を数え、決定でリザルトへ（仮）。P／START で一時停止。
// 拍・楽譜・ワールド・プレイヤーなどのメンバーは区分03 以降で足す。
#pragma once
#include "scene/Scene.h"
#include "core/GameClock.h"

class InGameScene : public Scene {
public:
    using Scene::Scene;
    void Enter() override;
    void Exit() override;
    void Update(float dt) override;
    void Draw() override;
    const wchar_t* Name() const override;
private:
    GameClock clock_;
};
