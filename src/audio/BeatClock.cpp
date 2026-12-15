#include "audio/BeatClock.h"

#include <algorithm>
#include <cmath>

#include "core/DxInclude.h"

namespace {

// 再生位置が動かないあいだ実時間で補間する上限。BGM が止まっているときに進みすぎないようにする。
constexpr double kMaxInterpMs = 100.0;

long long FloorDiv(long long a, long long b)
{
    long long q = a / b;
    if ((a % b != 0) && ((a < 0) != (b < 0))) --q;
    return q;
}

long long ReadPosMs(int handle)
{
    const long long pos = GetSoundCurrentTime(handle);
    return pos < 0 ? 0 : pos;
}

}  // namespace

void BeatClock::Configure(const BeatTiming& timing, double offsetMs)
{
    timing_ = timing;
    offsetMs_ = offsetMs;
}

void BeatClock::Start(int bgmHandle)
{
    bgm_ = bgmHandle;
    running_ = true;
    paused_ = false;

    const long long total = GetSoundTotalTime(bgm_);
    bgmLengthMs_ = total > 0 ? static_cast<double>(total) : 0.0;

    rawPosMs_ = ReadPosMs(bgm_);
    prevRawMs_ = rawPosMs_;
    prevRealUs_ = GetNowHiPerformanceCount();
    loopCount_ = 0;
    songMs_ = static_cast<double>(rawPosMs_) + offsetMs_;
    // 開始した時点のマスから出す（それより前のマスは追いつきで出さない）
    currentSlot_ = static_cast<long long>(std::floor(songMs_ / timing_.SlotMs()));
    lastEmittedSlot_ = currentSlot_ - 1;
    newSlots_.clear();
    lastStepMs_ = 0.0;
}

void BeatClock::Stop()
{
    running_ = false;
    paused_ = false;
    newSlots_.clear();
}

void BeatClock::SetPaused(bool paused)
{
    if (paused_ == paused) return;
    paused_ = paused;
    // 再開したとき、止まっていた時間を補間に含めない
    prevRealUs_ = GetNowHiPerformanceCount();
}

bool BeatClock::Paused() const { return paused_; }
bool BeatClock::Running() const { return running_; }

void BeatClock::Update()
{
    newSlots_.clear();
    if (!running_) return;

    const long long nowUs = GetNowHiPerformanceCount();
    const long long raw = ReadPosMs(bgm_);
    rawPosMs_ = raw;

    if (paused_) {
        // 一時停止中は進めない。再開時に飛ばないよう基準だけ合わせる
        prevRawMs_ = raw;
        prevRealUs_ = nowUs;
        return;
    }

    const double loopLen = bgmLengthMs_ > 0.0 ? bgmLengthMs_ : timing_.LoopMs();

    if (raw != prevRawMs_) {
        long long step = raw - prevRawMs_;
        bool moved = true;
        if (step < 0) {
            if (static_cast<double>(-step) > loopLen * 0.5) {
                // BGM がループして先頭に戻った
                ++loopCount_;
                step += static_cast<long long>(std::llround(loopLen));
            } else {
                // 少しだけ戻った（揺れ）。動かなかったことにする
                moved = false;
            }
        }
        if (moved) {
            lastStepMs_ = static_cast<double>(step);
            prevRawMs_ = raw;
            prevRealUs_ = nowUs;
        }
    }

    // 最後に位置が動いてからの実時間で補間する
    double interpMs = static_cast<double>(nowUs - prevRealUs_) / 1000.0;
    interpMs = std::clamp(interpMs, 0.0, kMaxInterpMs);

    const double target = static_cast<double>(loopCount_) * loopLen
                        + static_cast<double>(prevRawMs_) + offsetMs_ + interpMs;
    // ループや補間の行き過ぎで戻っても、songMs は減らさない
    songMs_ = std::max(songMs_, target);

    currentSlot_ = static_cast<long long>(std::floor(songMs_ / timing_.SlotMs()));
    if (currentSlot_ > lastEmittedSlot_) {
        const long long count = currentSlot_ - lastEmittedSlot_;
        newSlots_.reserve(static_cast<size_t>(count));
        for (long long s = lastEmittedSlot_ + 1; s <= currentSlot_; ++s) newSlots_.push_back(s);
        lastEmittedSlot_ = currentSlot_;
        maxCatchUp_ = std::max(maxCatchUp_, static_cast<int>(std::min<long long>(count, 0x7fffffff)));
    }
}

const BeatTiming& BeatClock::Timing() const { return timing_; }
double BeatClock::SongMs() const { return songMs_; }
long long BeatClock::RawPosMs() const { return rawPosMs_; }
double BeatClock::BgmLengthMs() const { return bgmLengthMs_; }
long long BeatClock::LoopCount() const { return loopCount_; }
long long BeatClock::CurrentSlot() const { return currentSlot_; }

int BeatClock::SlotInBar() const
{
    const long long per = timing_.SlotsPerBar();
    return static_cast<int>(currentSlot_ - FloorDiv(currentSlot_, per) * per);
}

long long BeatClock::Bar() const
{
    return FloorDiv(currentSlot_, timing_.SlotsPerBar());
}

double BeatClock::SlotStartMs(long long globalSlot) const
{
    return static_cast<double>(globalSlot) * timing_.SlotMs();
}

const std::vector<long long>& BeatClock::NewSlots() const { return newSlots_; }
int BeatClock::MaxCatchUp() const { return maxCatchUp_; }
double BeatClock::LastPosStepMs() const { return lastStepMs_; }

void BeatClock::ResetStats()
{
    maxCatchUp_ = 0;
    lastStepMs_ = 0.0;
}
