// 復元ヘッダー（2026-12-10）: Release ビルド 2026-11-22 の PDB から型情報を書き戻したもの。
// 引数名・既定値・inline 関数・コメントは PDB に残らないため失われています。// +N はメンバーのオフセット。
#pragma once
#include "scene/Scene.h"

class TitleScene : public Scene {  // sizeof 24
public:
    virtual void Update(float) override;
    virtual void Draw() override;
    virtual const wchar_t* Name() const override;
private:
    int cursor_;  // +16
    float time_;  // +20
};
