// デバッグ表示（F1）と短い通知。宣言は recovered/src/core/DebugOverlay.h に合わせている。
// 使い方：毎フレーム BeginFrame(実時間の dt) → Set(名前, 値) を必要なだけ → Draw(フォント)。
// Set した行は BeginFrame で消えるので、毎フレーム Set し直す。
#pragma once
#include <string>
#include <utility>
#include <vector>

class DebugOverlay {
public:
    // dt は実時間の秒（FPS と実時間の計算に使う）。行を空にし、通知の残り時間を減らす。
    void BeginFrame(float dt);
    // 今の描画先に描く。fontHandle が -1 なら DxLib の既定のフォント。
    // 通知は表示 OFF のときも出す。
    void Draw(int fontHandle) const;
    void SetVisible(bool visible);
    void Toggle();
    bool Visible() const;
    void Set(const std::wstring& name, bool value);
    void Set(const std::wstring& name, double value);
    void Set(const std::wstring& name, float value);
    void Set(const std::wstring& name, int value);
    void Set(const std::wstring& name, const std::wstring& value);
    // 画面に seconds 秒だけ短い通知を出す。
    void Notify(const std::wstring& text, float seconds);
    float Fps() const;
    double RealElapsed() const;  // 起動からの実時間（秒）
private:
    bool visible_ = false;
    float fps_ = 0.0f;
    int frameCount_ = 0;
    float fpsTimer_ = 0.0f;
    double realElapsed_ = 0.0;
    std::vector<std::pair<std::wstring, std::wstring>> entries_;
    std::wstring notice_;
    float noticeTime_ = 0.0f;
};

// アプリ全体で1つのデバッグ表示。App とシーンの両方から使う。
// 復元の App・GameContext にメンバーが無いため、ここから取る（03_04）。
DebugOverlay& TheDebugOverlay();
