#include "core/Input.h"

#include <algorithm>
#include <cmath>

#include "core/DxInclude.h"

const int Input::kActionCount = static_cast<int>(Action::Count);

namespace {

// ボタン番号（PAD_INPUT_1〜28）をマスクにする。PAD_INPUT_1 = 0x10 なので 1 → bit4。
int PadButtonMask(int number)
{
    if (number < 1 || number > 28) return 0;
    return 1 << (number + 3);
}

constexpr int kDefaultDecide = 1;  // A
constexpr int kDefaultCancel = 2;  // B
constexpr int kDefaultPause = 8;   // START

}  // namespace

void Input::ApplyConfig(const IniFile& config)
{
    stickDeadzone_ = std::clamp(config.GetFloat("input", "stick_deadzone", 0.25f), 0.0f, 0.95f);
    repeatDelay_ = std::max(0.0f, config.GetFloat("input", "repeat_delay", 0.35f));
    repeatInterval_ = std::max(0.0f, config.GetFloat("input", "repeat_interval", 0.08f));
    padDecideBit_ = PadButtonMask(config.GetInt("input", "pad_decide", kDefaultDecide));
    padCancelBit_ = PadButtonMask(config.GetInt("input", "pad_cancel", kDefaultCancel));
    padPauseBit_ = PadButtonMask(config.GetInt("input", "pad_pause", kDefaultPause));
}

void Input::Update(float dt)
{
    // ---- 生の状態
    std::copy(std::begin(keys_), std::end(keys_), std::begin(prevKeys_));
    GetHitKeyStateAll(keys_);

    padConnected_ = GetJoypadNum() > 0;
    pad_ = padConnected_ ? GetJoypadInputState(DX_INPUT_PAD1) : 0;
    stick_ = {};
    if (padConnected_) {
        int ax = 0;
        int ay = 0;
        GetJoypadAnalogInput(&ax, &ay, DX_INPUT_PAD1);  // -1000〜1000、下が +
        stick_.x = std::clamp(ax / 1000.0f, -1.0f, 1.0f);
        stick_.y = std::clamp(ay / 1000.0f, -1.0f, 1.0f);
    }

    // ---- 移動（キーボード優先、なければ左スティック）
    float kx = 0.0f;
    float ky = 0.0f;
    if (keys_[KEY_INPUT_A] || keys_[KEY_INPUT_LEFT]) kx -= 1.0f;
    if (keys_[KEY_INPUT_D] || keys_[KEY_INPUT_RIGHT]) kx += 1.0f;
    if (keys_[KEY_INPUT_W] || keys_[KEY_INPUT_UP]) ky -= 1.0f;
    if (keys_[KEY_INPUT_S] || keys_[KEY_INPUT_DOWN]) ky += 1.0f;

    move_ = {};
    moveSource_ = L"none";
    if (kx != 0.0f || ky != 0.0f) {
        const float len = std::sqrt(kx * kx + ky * ky);
        move_ = {kx / len, ky / len};
        moveSource_ = L"keys";
    } else {
        // 円形のデッドゾーン。外側は 0〜1 に引き伸ばす
        const float len = std::sqrt(stick_.x * stick_.x + stick_.y * stick_.y);
        if (len > stickDeadzone_ && len > 0.0f) {
            const float scaled = std::min(1.0f, (len - stickDeadzone_) / (1.0f - stickDeadzone_));
            move_ = {stick_.x / len * scaled, stick_.y / len * scaled};
            moveSource_ = L"stick";
        }
    }

    // ---- アクションとリピート
    prev_ = now_;
    for (int i = 0; i < kActionCount; ++i) {
        const bool on = Evaluate(static_cast<Action>(i));
        now_[i] = on;
        repeat_[i] = false;
        if (!on) {
            holdTime_[i] = 0.0f;
            nextRepeat_[i] = 0.0f;
        } else if (!prev_[i]) {
            // 押した瞬間
            repeat_[i] = true;
            holdTime_[i] = 0.0f;
            nextRepeat_[i] = repeatDelay_;
        } else {
            holdTime_[i] += std::max(0.0f, dt);
            if (holdTime_[i] >= nextRepeat_[i]) {
                repeat_[i] = true;  // 1フレームに1回まで
                if (repeatInterval_ > 0.0f) {
                    nextRepeat_[i] += repeatInterval_;
                    // dt が大きくて追い越したときは、今から数え直す
                    if (nextRepeat_[i] <= holdTime_[i]) nextRepeat_[i] = holdTime_[i] + repeatInterval_;
                } else {
                    nextRepeat_[i] = holdTime_[i];  // 間隔 0 なら毎フレーム
                }
            }
        }
    }
}

bool Input::Pressed(Action a) const
{
    const int i = static_cast<int>(a);
    return i >= 0 && i < kActionCount && now_[i] && !prev_[i];
}

bool Input::Held(Action a) const
{
    const int i = static_cast<int>(a);
    return i >= 0 && i < kActionCount && now_[i];
}

bool Input::Released(Action a) const
{
    const int i = static_cast<int>(a);
    return i >= 0 && i < kActionCount && !now_[i] && prev_[i];
}

bool Input::Repeat(Action a) const
{
    const int i = static_cast<int>(a);
    return i >= 0 && i < kActionCount && repeat_[i];
}

Vec2 Input::Move() const { return move_; }

bool Input::KeyPressed(int keyCode) const
{
    if (keyCode < 0 || keyCode >= 256) return false;
    return keys_[keyCode] != 0 && prevKeys_[keyCode] == 0;
}

bool Input::KeyHeld(int keyCode) const
{
    if (keyCode < 0 || keyCode >= 256) return false;
    return keys_[keyCode] != 0;
}

bool Input::PadConnected() const { return padConnected_; }
Vec2 Input::StickRaw() const { return stick_; }
int Input::PadBits() const { return pad_; }
const wchar_t* Input::MoveSource() const { return moveSource_; }

bool Input::Evaluate(Action a) const
{
    switch (a) {
    case Action::Decide:
        return keys_[KEY_INPUT_Z] || keys_[KEY_INPUT_RETURN] || (pad_ & padDecideBit_);
    case Action::Cancel:
        return keys_[KEY_INPUT_X] || keys_[KEY_INPUT_BACK] || (pad_ & padCancelBit_);
    case Action::Up:
        return keys_[KEY_INPUT_UP] || keys_[KEY_INPUT_W] || (pad_ & PAD_INPUT_UP);
    case Action::Down:
        return keys_[KEY_INPUT_DOWN] || keys_[KEY_INPUT_S] || (pad_ & PAD_INPUT_DOWN);
    case Action::Left:
        return keys_[KEY_INPUT_LEFT] || keys_[KEY_INPUT_A] || (pad_ & PAD_INPUT_LEFT);
    case Action::Right:
        return keys_[KEY_INPUT_RIGHT] || keys_[KEY_INPUT_D] || (pad_ & PAD_INPUT_RIGHT);
    case Action::Pause:
        return keys_[KEY_INPUT_P] || (pad_ & padPauseBit_);
    default:
        return false;
    }
}
