// 音符を置く・動かすときの判定。置けないときは理由（PlaceResult）と、引っかかった場所を返す。
// 宣言は recovered/src/score/ScoreRules.h（11/22 ビルドの PDB から復元）に合わせている。
// 判定の順：OutOfRange → BadNote → CrossBarEnd → Stack/StackLimit（Move は NoMerge も）→ PitchOccupied → ChordLimit → Ok
// （Move は NotFound → OutOfRange → SameSlot の後に上の順）。
#pragma once
#include <vector>
#include "score/Score.h"
#include "core/Config.h"

struct ScoreRuleSettings {
public:
    // [score] の lengths・chord_limit・chord_count_sustain・stack_counts_for_chord・max_stack・allow_cross_bar・move_merge
    static ScoreRuleSettings FromConfig(const IniFile& ini);

    std::vector<int> lengths{ 1, 2, 4 };  // 使える長さ（マス数）。空なら 1 以上なら何でも
    int chordLimit = 3;                   // 1マスの音数の上限。0 以下なら上限なし
    bool chordCountsSustain = true;       // 伸ばし中の音も数える
    bool stackCountsForChord = false;     // 重ね数ぶん数える
    int maxStack = 0;                     // 重ね数の上限。0 以下なら上限なし（questions.md Q19）
    bool allowCrossBar = false;           // 小節の終わりをまたぐ長音を許す（最後の小節なら頭へ回る）
    bool moveCanMerge = true;             // 同じ音符の上へ動かして重ねる
};

enum class PlaceResult {
    Ok = 0,
    Stack = 1,
    SameSlot = 2,
    NotFound = 3,
    BadNote = 4,
    OutOfRange = 5,
    CrossBarEnd = 6,
    PitchOccupied = 7,
    ChordLimit = 8,
    StackLimit = 9,
    NoMerge = 10,
};

struct PlaceCheck {
public:
    bool Allowed() const;  // Ok か Stack

    PlaceResult result = PlaceResult::Ok;
    int bar = -1;      // 引っかかった（Stack なら重ね先の）小節
    int slot = -1;     // 引っかかった（Stack なら重ね先の）マス
    int otherId = 0;   // 重ね先・同じ音の音符の id（無ければ 0）
    int voices = 0;    // ChordLimit のとき、そのマスの音数（置く音を含む）
};

namespace ScoreRules {

// 置く。返り値は置いた（Stack なら重ね先の）音符の id。置けなければ -1。
int Place(Score& score, const ScoreRuleSettings& rules, int lane, int bar, int slot, int pitch, int length, PlaceCheck* outCheck);
// 同じレーンの (bar, slot) へ動かす。音高・長さは変えない。
bool Move(Score& score, const ScoreRuleSettings& rules, int noteId, int bar, int slot, PlaceCheck* outCheck);
PlaceCheck CheckMove(const Score& score, const ScoreRuleSettings& rules, int noteId, int bar, int slot);
// 1小節の全マスの判定（添字がマス）。
std::vector<PlaceCheck> CheckPlaceAllSlots(const Score& score, const ScoreRuleSettings& rules, int lane, int bar, int pitch, int length);
std::vector<PlaceCheck> CheckMoveAllSlots(const Score& score, const ScoreRuleSettings& rules, int noteId, int bar);
const wchar_t* Reason(PlaceResult r);      // 日本語の理由（例：和音の上限）
const wchar_t* ResultName(PlaceResult r);  // 列挙名（例：ChordLimit）

}  // namespace ScoreRules
