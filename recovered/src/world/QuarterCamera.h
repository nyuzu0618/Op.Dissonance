// 復元ヘッダー（2026-12-10）: Release ビルド 2026-11-22 の PDB から型情報を書き戻したもの。
// 引数名・既定値・inline 関数・コメントは PDB に残らないため失われています。// +N はメンバーのオフセット。
#pragma once
#include "core/DxInclude.h"
#include "core/Config.h"

class QuarterCamera {  // sizeof 48
public:
    void Configure(const IniFile&);
    void SnapTo(float, float);
    void Follow(float, float, float);
    void Apply(int, int) const;
    VECTOR Position() const;
    VECTOR Target() const;
    float YawRad() const;
    void ScreenToWorldDir(float, float, float&, float&) const;
    void WorldToScreenDir(float, float, float&, float&) const;
private:
    float pitch_;  // +0
    float yaw_;  // +4
    float distance_;  // +8
    float fov_;  // +12
    float near_;  // +16
    float far_;  // +20
    float targetHeight_;  // +24
    float followRate_;  // +28
    bool ortho_;  // +32
    float orthoSize_;  // +36
    float tx_;  // +40
    float tz_;  // +44
};
