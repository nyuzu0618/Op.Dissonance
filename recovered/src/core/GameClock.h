// 復元ヘッダー（2026-12-10）: Release ビルド 2026-11-22 の PDB から型情報を書き戻したもの。
// 引数名・既定値・inline 関数・コメントは PDB に残らないため失われています。// +N はメンバーのオフセット。
#pragma once

class GameClock {  // sizeof 24
public:
    void Reset();
    void Tick(float);
    double Time() const;
    float Delta() const;
    void SetPaused(bool);
    bool Paused() const;
    void SetScale(float);
    float Scale() const;
    void Skip(double);
    void JumpTo(double);
private:
    double time_;  // +0
    float delta_;  // +8
    float scale_;  // +12
    bool paused_;  // +16
};
