// 【仮】区分05 で ScorePlayer に置き換えるまでのテスト用の演奏。
#include "audio/TestScorePlayer.h"

#include <algorithm>

#include "core/Config.h"
#include "core/DxInclude.h"
#include "core/Paths.h"
#include "core/Text.h"

bool TestScorePlayer::Load(const std::string& fileName, const SoundBank& bank)
{
    notes_.clear();
    bars_ = 1;
    ResetStats();

    CsvTable csv;
    if (!csv.Load(Paths::Data(fileName))) {
        AppLogAdd("[TestScorePlayer] 読めません：%s\n", csv.LastError().c_str());
        return false;
    }
    // slot が小節のマス数より大きい音は、一致するマスが無いので鳴らないだけ
    for (int row = 0; row < csv.RowCount(); ++row) {
        const int bar = csv.GetInt(row, "bar", 0);
        if (bar <= 0) continue;  // 見出し以外のコメント行・空の行
        const int slot = csv.GetInt(row, "slot", 0);
        const int degree = csv.GetInt(row, "degree", -1);
        const int octave = csv.GetInt(row, "octave", 0);
        const int length = csv.GetInt(row, "length", 1);
        const int lengthIndex = bank.LengthIndexFromSlots(length);
        if (slot <= 0 || degree < 0 || degree >= SoundBank::kDegrees || octave < 0 ||
            octave >= SoundBank::kOctaves || lengthIndex < 0) {
            AppLogAdd("[TestScorePlayer] %d 行目を飛ばします（bar %d slot %d degree %d octave %d length %d）\n",
                      row + 2, bar, slot, degree, octave, length);
            continue;
        }
        notes_.push_back(Note{bar - 1, slot - 1, degree, octave, lengthIndex});
        bars_ = std::max(bars_, bar);
    }
    AppLogAdd("[TestScorePlayer] %s：%d 音、%d 小節\n", fileName.c_str(), NoteCount(), bars_);
    return true;
}

void TestScorePlayer::Attach(BeatEvents& events, const SoundBank& bank, double skipLateMs)
{
    Detach(events);
    const SoundBank* b = &bank;
    subscription_ = events.Subscribe(BeatEventType::Slot,
                                     [this, b, skipLateMs](const BeatEvent& ev) { OnSlot(ev, *b, skipLateMs); });
}

void TestScorePlayer::Detach(BeatEvents& events)
{
    if (subscription_ != 0) events.Unsubscribe(subscription_);
    subscription_ = 0;
}

int TestScorePlayer::NoteCount() const { return static_cast<int>(notes_.size()); }
int TestScorePlayer::Bars() const { return bars_; }
const std::wstring& TestScorePlayer::LastPlayed() const { return lastPlayed_; }
int TestScorePlayer::SkippedCount() const { return skipped_; }
int TestScorePlayer::PlayedCount() const { return played_; }
double TestScorePlayer::MaxLateMs() const { return maxLateMs_; }

void TestScorePlayer::ResetStats()
{
    lastPlayed_.clear();
    skipped_ = 0;
    played_ = 0;
    maxLateMs_ = 0.0;
}

void TestScorePlayer::OnSlot(const BeatEvent& ev, const SoundBank& bank, double skipLateMs)
{
    if (notes_.empty()) return;
    const int bar = static_cast<int>(ev.bar % bars_);
    std::wstring names;
    for (const Note& n : notes_) {
        if (n.bar != bar || n.slot != ev.slot) continue;
        maxLateMs_ = std::max(maxLateMs_, ev.lateMs);
        if (ev.lateMs > skipLateMs) {
            ++skipped_;  // 遅れすぎた音は鳴らさない（後から鳴るとずれて聞こえるため）
            continue;
        }
        if (bank.PlayNote(n.degree, n.octave, n.lengthIndex)) {
            ++played_;
            if (!names.empty()) names += L' ';
            names += Text::Utf8ToWide(bank.NoteName(n.degree, n.octave));
        }
    }
    if (!names.empty()) lastPlayed_ = names;
}
