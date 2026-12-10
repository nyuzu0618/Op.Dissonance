// 復元ヘッダー（2026-12-10）: Release ビルド 2026-11-22 の PDB から型情報を書き戻したもの。
// 引数名・既定値・inline 関数・コメントは PDB に残らないため失われています。// +N はメンバーのオフセット。
#pragma once
#include <string>
#include <utility>
#include <vector>

class DebugOverlay {  // sizeof 88
public:
    void BeginFrame(float);
    void Draw(int) const;
    void SetVisible(bool);
    void Toggle();
    bool Visible() const;
    void Set(const std::wstring&, bool);
    void Set(const std::wstring&, double);
    void Set(const std::wstring&, float);
    void Set(const std::wstring&, int);
    void Set(const std::wstring&, const std::wstring&);
    void Notify(const std::wstring&, float);
    float Fps() const;
    double RealElapsed() const;
private:
    bool visible_;  // +0
    float fps_;  // +4
    int frameCount_;  // +8
    float fpsTimer_;  // +12
    double realElapsed_;  // +16
    std::vector<std::pair<std::wstring,std::wstring>> entries_;  // +24
    std::wstring notice_;  // +48
    float noticeTime_;  // +80
};
