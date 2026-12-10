// 復元ヘッダー（2026-12-10）: Release ビルド 2026-11-22 の PDB から型情報を書き戻したもの。
// 引数名・既定値・inline 関数・コメントは PDB に残らないため失われています。// +N はメンバーのオフセット。
#pragma once
#include <vector>
#include "score/Score.h"
#include "core/Config.h"

struct ScoreRuleSettings {  // sizeof 40
public:
    static ScoreRuleSettings FromConfig(const IniFile&);

    std::vector<int> lengths;  // +0
    int chordLimit;  // +24
    bool chordCountsSustain;  // +28
    bool stackCountsForChord;  // +29
    int maxStack;  // +32
    bool allowCrossBar;  // +36
    bool moveCanMerge;  // +37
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

struct PlaceCheck {  // sizeof 20
public:
    bool Allowed() const;

    PlaceResult result;  // +0
    int bar;  // +4
    int slot;  // +8
    int otherId;  // +12
    int voices;  // +16
};

namespace ScoreRules {

int Place(Score& score, const ScoreRuleSettings& rules, int lane, int bar, int slot, int pitch, int length, PlaceCheck* outCheck);  // 引数の意味は推定
bool Move(Score& score, const ScoreRuleSettings& rules, int noteId, int bar, int slot, PlaceCheck* outCheck);  // 引数の意味は推定
PlaceCheck CheckMove(const Score& score, const ScoreRuleSettings& rules, int noteId, int bar, int slot);
std::vector<PlaceCheck> CheckPlaceAllSlots(const Score& score, const ScoreRuleSettings& rules, int lane, int bar, int pitch, int length);
std::vector<PlaceCheck> CheckMoveAllSlots(const Score& score, const ScoreRuleSettings& rules, int noteId, int bar);
const wchar_t* Reason(PlaceResult r);      // 日本語の理由（例：和音の上限）
const wchar_t* ResultName(PlaceResult r);  // 列挙名（例：ChordLimit）

}  // namespace ScoreRules
