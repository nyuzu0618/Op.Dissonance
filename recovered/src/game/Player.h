// 復元ヘッダー（2026-12-10）: Release ビルド 2026-11-22 の PDB から型情報を書き戻したもの。
// 引数名・既定値・inline 関数・コメントは PDB に残らないため失われています。// +N はメンバーのオフセット。
#pragma once
#include "core/Input.h"
#include "world/QuarterCamera.h"
#include "world/Stage.h"
#include "world/SpriteBatch.h"
#include "world/SpriteSheet.h"

class Player {  // sizeof 64
public:
    void Configure(const IniFile&);
    void Reset(float, float);
    void Update(const Vec2&, const QuarterCamera&, const Stage&, float);
    void Pulse(float);
    void Draw(SpriteBatch&, const SpriteSheet&) const;
    void Damage(int);
    void HealFull();
    float X() const;
    float Z() const;
    int Dir() const;
    int Frame() const;
    bool Moving() const;
    float Speed() const;
    int Hp() const;
    int MaxHp() const;
    float Radius() const;
private:
    float speed_;  // +0
    float radius_;  // +4
    int maxHp_;  // +8
    float walkFrameSec_;  // +12
    float minMove_;  // +16
    int pulsePx_;  // +20
    float pulseDecay_;  // +24
    float x_;  // +28
    float z_;  // +32
    int hp_;  // +36
    int dir_;  // +40
    int frame_;  // +44
    float frameTimer_;  // +48
    bool moving_;  // +52
    float lastSpeed_;  // +56
    float pulse_;  // +60
};
