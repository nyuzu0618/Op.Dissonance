// キーボードとパッド（1P）をまとめた入力。
// 宣言は recovered/src/core/Input.h に合わせている。
#pragma once
#include <array>
#include "core/Config.h"

struct Vec2 {
    float x = 0.0f;
    float y = 0.0f;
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

class Input {
public:
    // [input] の stick_deadzone / repeat_delay / repeat_interval / pad_decide / pad_cancel / pad_pause を読む。
    // pad_〜 はパッドのボタン番号（DxLib の PAD_INPUT_1〜28 の番号。1=A、2=B、8=START）。
    void ApplyConfig(const IniFile& config);
    // 毎フレーム1回呼ぶ。dt は実時間の秒（リピートの計算に使う）。
    void Update(float dt);

    bool Pressed(Action a) const;   // このフレームで押した
    bool Held(Action a) const;      // 押している
    bool Released(Action a) const;  // このフレームで離した
    // 押した瞬間と、押しっぱなしで repeat_delay 秒後から repeat_interval 秒ごとに true。
    bool Repeat(Action a) const;

    // 移動ベクトル（長さ 0〜1、画面座標なので下が +y）。キーボードが優先。
    Vec2 Move() const;
    bool KeyPressed(int keyCode) const;  // KEY_INPUT_〜
    bool KeyHeld(int keyCode) const;
    bool PadConnected() const;
    Vec2 StickRaw() const;  // デッドゾーン前の左スティック（-1〜1）
    int PadBits() const;    // GetJoypadInputState の値
    // 移動がどこから来たか：L"keys" / L"stick" / L"none"
    const wchar_t* MoveSource() const;
private:
    bool Evaluate(Action a) const;

    static const int kActionCount;
    char keys_[256] = {};
    char prevKeys_[256] = {};
    int pad_ = 0;
    bool padConnected_ = false;
    Vec2 stick_;
    Vec2 move_;
    const wchar_t* moveSource_ = L"none";
    std::array<bool, 7> now_ = {};
    std::array<bool, 7> prev_ = {};
    std::array<bool, 7> repeat_ = {};
    std::array<float, 7> holdTime_ = {};
    std::array<float, 7> nextRepeat_ = {};
    float stickDeadzone_ = 0.25f;
    float repeatDelay_ = 0.35f;
    float repeatInterval_ = 0.08f;
    int padDecideBit_ = 0x10;   // マスク。既定は PAD_INPUT_1（A）。ApplyConfig で変わる
    int padCancelBit_ = 0x20;   // PAD_INPUT_2（B）
    int padPauseBit_ = 0x800;   // PAD_INPUT_8（START）
};
