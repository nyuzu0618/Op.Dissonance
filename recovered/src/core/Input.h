// 復元ヘッダー（2026-12-10）: Release ビルド 2026-11-22 の PDB から型情報を書き戻したもの。
// 引数名・既定値・inline 関数・コメントは PDB に残らないため失われています。// +N はメンバーのオフセット。
#pragma once
#include <array>
#include "core/Config.h"

struct Vec2 {  // sizeof 8
public:
    float x;  // +0
    float y;  // +4
};

enum class Action {
    Decide = 0,
    Cancel = 1,
    Up = 2,
    Down = 3,
    Left = 4,
    Right = 5,
    Pause = 6,
    Count = 7,
};

class Input {  // sizeof 648
public:
    void ApplyConfig(const IniFile&);
    void Update(float);
    bool Pressed(Action) const;
    bool Held(Action) const;
    bool Released(Action) const;
    bool Repeat(Action) const;
    Vec2 Move() const;
    bool KeyPressed(int) const;
    bool KeyHeld(int) const;
    bool PadConnected() const;
    Vec2 StickRaw() const;
    int PadBits() const;
    const wchar_t* MoveSource() const;
private:
    bool Evaluate(Action) const;

    static const int kActionCount;
    char keys_[256];  // +0
    char prevKeys_[256];  // +256
    int pad_;  // +512
    bool padConnected_;  // +516
    Vec2 stick_;  // +520
    Vec2 move_;  // +528
    const wchar_t* moveSource_;  // +536
    std::array<bool,7> now_;  // +544
    std::array<bool,7> prev_;  // +551
    std::array<bool,7> repeat_;  // +558
    std::array<float,7> holdTime_;  // +568
    std::array<float,7> nextRepeat_;  // +596
    float stickDeadzone_;  // +624
    float repeatDelay_;  // +628
    float repeatInterval_;  // +632
    int padDecideBit_;  // +636
    int padCancelBit_;  // +640
    int padPauseBit_;  // +644
};
