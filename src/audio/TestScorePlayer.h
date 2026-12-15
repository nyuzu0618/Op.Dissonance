// テスト用の演奏：data/test_score.csv の音符を、拍（BeatEvents の Slot）に合わせて鳴らす。
// 【仮】楽譜システム（区分04・05）の前に「拍と音が合うか」を確かめるためのもの。
//       区分05 で ScorePlayer に置き換えたら消す。
// 宣言は recovered/src/audio/TestScorePlayer.h（11/22 ビルドの PDB から復元）に合わせている。
// played の数（played_・PlayedCount）だけは復元に無く、03_05 の完了条件のために足した（questions.md Q18）。
#pragma once
#include <string>
#include <vector>
#include "audio/BeatEvents.h"
#include "audio/SoundBank.h"

class TestScorePlayer {
public:
    struct Note {
    public:
        int bar = 0;          // 楽譜の小節（0始まり。CSV では 1始まり）
        int slot = 0;         // 小節内のマス（0始まり。CSV では 1始まり）
        int degree = 0;       // 0=ド〜6=シ
        int octave = 0;       // 0〜SoundBank::kOctaves-1
        int lengthIndex = 0;  // SoundBank の長さの番号
    };
    // fileName は data/ からの名前（例 "test_score.csv"）。
    // 列は bar・slot・degree・octave・length（length はマス数 1/2/4）。形は仮。
    // bar が数でない行（# で始まる行など）は飛ばす。
    bool Load(const std::string& fileName, const SoundBank& bank);
    // BeatEvents の Slot に登録する。lateMs が skipLateMs を超えたマスは鳴らさず数える。
    void Attach(BeatEvents& events, const SoundBank& bank, double skipLateMs);
    void Detach(BeatEvents& events);
    int NoteCount() const;
    int Bars() const;  // 楽譜の小節数（この小節数でくり返す）
    const std::wstring& LastPlayed() const;  // 最後に鳴らした音名（和音は空白区切り）
    int SkippedCount() const;
    int PlayedCount() const;  // 復元に無い（Q18）
    double MaxLateMs() const;
    void ResetStats();
private:
    void OnSlot(const BeatEvent& ev, const SoundBank& bank, double skipLateMs);

    std::vector<TestScorePlayer::Note> notes_;
    int bars_ = 1;
    int subscription_ = 0;
    std::wstring lastPlayed_;
    int skipped_ = 0;
    int played_ = 0;  // 復元に無い（Q18）
    double maxLateMs_ = 0.0;
};
