#include "score/ScoreRules.h"
#include <algorithm>

namespace {

bool LengthOk(const ScoreRuleSettings& rules, int length)
{
    if (length < 1) return false;
    if (rules.lengths.empty()) return true;
    return std::find(rules.lengths.begin(), rules.lengths.end(), length) != rules.lengths.end();
}

int Weight(const ScoreRuleSettings& rules, const ScoreNote& note)
{
    return rules.stackCountsForChord ? note.stack : 1;
}

// (bar, slot) から length マスのうち、和音を数えるマスで音数が上限を超えるか。
// addWeight は足す音の重さ。excludeId の音符は数えない（動かす音符自身）。
bool ChordExceeded(const Score& score, const ScoreRuleSettings& rules, int lane, int bar, int slot, int length,
                   int addWeight, int excludeId, PlaceCheck& check)
{
    if (rules.chordLimit <= 0) return false;
    // 伸ばし中を数えないなら、置く音も鳴り始めのマスだけで数える。
    const int count = rules.chordCountsSustain ? length : 1;
    for (int k = 0; k < count; ++k) {
        int b = 0, s = 0;
        score.Advance(bar, slot, k, b, s);
        int voices = addWeight;
        if (rules.chordCountsSustain) {
            for (const SoundingNote& sn : score.NotesSoundingAt(lane, b, s)) {
                if (sn.note->id != excludeId) voices += Weight(rules, *sn.note);
            }
        } else {
            for (const ScoreNote* n : score.NotesStartingAt(lane, b, s)) {
                if (n->id != excludeId) voices += Weight(rules, *n);
            }
        }
        if (voices > rules.chordLimit) {
            check.result = PlaceResult::ChordLimit;
            check.bar = b;
            check.slot = s;
            check.voices = voices;
            return true;
        }
    }
    return false;
}

// 置く・動かすの共通の判定。moving が null なら新しく置く。
PlaceCheck CheckAt(const Score& score, const ScoreRuleSettings& rules, int lane, int bar, int slot,
                   int pitch, int length, const ScoreNote* moving)
{
    PlaceCheck check;
    check.bar = bar;
    check.slot = slot;
    if (!score.ValidLane(lane) || !score.ValidBar(bar) || !score.ValidSlot(slot)) {
        check.result = PlaceResult::OutOfRange;
        return check;
    }
    if (pitch < 0 || pitch >= Score::kPitches || !LengthOk(rules, length)) {
        check.result = PlaceResult::BadNote;
        return check;
    }
    if (slot + length > score.SlotsPerBar() && (!rules.allowCrossBar || length > score.LoopSlots())) {
        check.result = PlaceResult::CrossBarEnd;
        return check;
    }
    const int excludeId = moving ? moving->id : 0;
    const int addWeight = moving ? Weight(rules, *moving) : 1;

    // 同じ音高・長さ・開始マスの音符があれば重ねる。
    for (const ScoreNote& note : score.Bar(lane, bar).notes) {
        if (note.id == excludeId || note.start != slot || !note.SameKind(pitch, length)) continue;
        check.otherId = note.id;
        if (moving && !rules.moveCanMerge) {
            check.result = PlaceResult::NoMerge;
            return check;
        }
        const int addStack = moving ? moving->stack : 1;
        if (rules.maxStack > 0 && note.stack + addStack > rules.maxStack) {
            check.result = PlaceResult::StackLimit;
            return check;
        }
        // 重ね数を和音に数えるなら、重ねて増える分も上限を確かめる（questions.md Q20）。
        if (rules.stackCountsForChord &&
            ChordExceeded(score, rules, lane, bar, slot, length, addStack, excludeId, check)) {
            return check;
        }
        check.result = PlaceResult::Stack;
        return check;
    }

    // かかるマスのどこかで同じ音が鳴っているか。
    for (int k = 0; k < length; ++k) {
        int b = 0, s = 0;
        score.Advance(bar, slot, k, b, s);
        for (const SoundingNote& sn : score.NotesSoundingAt(lane, b, s)) {
            if (sn.note->id == excludeId || sn.note->pitch != pitch) continue;
            check.result = PlaceResult::PitchOccupied;
            check.bar = b;
            check.slot = s;
            check.otherId = sn.note->id;
            return check;
        }
    }

    if (ChordExceeded(score, rules, lane, bar, slot, length, addWeight, excludeId, check)) return check;

    check.result = PlaceResult::Ok;
    return check;
}

}  // namespace

ScoreRuleSettings ScoreRuleSettings::FromConfig(const IniFile& ini)
{
    ScoreRuleSettings r;
    if (ini.Has("score", "lengths")) {
        r.lengths = ConfigParse::ToIntList(ini.GetString("score", "lengths", ""));
    }
    r.chordLimit = ini.GetInt("score", "chord_limit", r.chordLimit);
    r.chordCountsSustain = ini.GetBool("score", "chord_count_sustain", r.chordCountsSustain);
    r.stackCountsForChord = ini.GetBool("score", "stack_counts_for_chord", r.stackCountsForChord);
    r.maxStack = ini.GetInt("score", "max_stack", r.maxStack);
    r.allowCrossBar = ini.GetBool("score", "allow_cross_bar", r.allowCrossBar);
    r.moveCanMerge = ini.GetBool("score", "move_merge", r.moveCanMerge);
    return r;
}

bool PlaceCheck::Allowed() const
{
    return result == PlaceResult::Ok || result == PlaceResult::Stack;
}

namespace ScoreRules {

int Place(Score& score, const ScoreRuleSettings& rules, int lane, int bar, int slot, int pitch, int length, PlaceCheck* outCheck)
{
    const PlaceCheck check = CheckAt(score, rules, lane, bar, slot, pitch, length, nullptr);
    if (outCheck) *outCheck = check;
    if (check.result == PlaceResult::Ok) {
        return score.AddNoteRaw(lane, bar, slot, pitch, length, 1);
    }
    if (check.result == PlaceResult::Stack) {
        const ScoreNote* target = score.Find(check.otherId, nullptr);
        if (!target || !score.SetStackRaw(check.otherId, target->stack + 1)) return -1;
        return check.otherId;
    }
    return -1;
}

PlaceCheck CheckMove(const Score& score, const ScoreRuleSettings& rules, int noteId, int bar, int slot)
{
    PlaceCheck check;
    check.bar = bar;
    check.slot = slot;
    NoteLocation loc;
    const ScoreNote* note = score.Find(noteId, &loc);
    if (!note) {
        check.result = PlaceResult::NotFound;
        return check;
    }
    if (!score.ValidBar(bar) || !score.ValidSlot(slot)) {
        check.result = PlaceResult::OutOfRange;
        return check;
    }
    if (loc.bar == bar && note->start == slot) {
        check.result = PlaceResult::SameSlot;
        return check;
    }
    return CheckAt(score, rules, loc.lane, bar, slot, note->pitch, note->length, note);
}

bool Move(Score& score, const ScoreRuleSettings& rules, int noteId, int bar, int slot, PlaceCheck* outCheck)
{
    const PlaceCheck check = CheckMove(score, rules, noteId, bar, slot);
    if (outCheck) *outCheck = check;
    if (check.result == PlaceResult::Ok) {
        return score.MoveNoteRaw(noteId, bar, slot);
    }
    if (check.result == PlaceResult::Stack) {
        const ScoreNote* moving = score.Find(noteId, nullptr);
        const ScoreNote* target = score.Find(check.otherId, nullptr);
        if (!moving || !target) return false;
        const int stack = target->stack + moving->stack;
        return score.SetStackRaw(check.otherId, stack) && score.RemoveNoteRaw(noteId);
    }
    return false;
}

std::vector<PlaceCheck> CheckPlaceAllSlots(const Score& score, const ScoreRuleSettings& rules, int lane, int bar, int pitch, int length)
{
    std::vector<PlaceCheck> out;
    out.reserve(static_cast<size_t>(std::max(0, score.SlotsPerBar())));
    for (int slot = 0; slot < score.SlotsPerBar(); ++slot) {
        out.push_back(CheckAt(score, rules, lane, bar, slot, pitch, length, nullptr));
    }
    return out;
}

std::vector<PlaceCheck> CheckMoveAllSlots(const Score& score, const ScoreRuleSettings& rules, int noteId, int bar)
{
    std::vector<PlaceCheck> out;
    out.reserve(static_cast<size_t>(std::max(0, score.SlotsPerBar())));
    for (int slot = 0; slot < score.SlotsPerBar(); ++slot) {
        out.push_back(CheckMove(score, rules, noteId, bar, slot));
    }
    return out;
}

const wchar_t* Reason(PlaceResult r)
{
    switch (r) {
    case PlaceResult::Ok: return L"置ける";
    case PlaceResult::Stack: return L"重ねて強化";
    case PlaceResult::SameSlot: return L"今と同じマス";
    case PlaceResult::NotFound: return L"音符がない";
    case PlaceResult::BadNote: return L"使えない音符";
    case PlaceResult::OutOfRange: return L"楽譜の外";
    case PlaceResult::CrossBarEnd: return L"小節の終わりをはみ出す";
    case PlaceResult::PitchOccupied: return L"同じ音が鳴っている";
    case PlaceResult::ChordLimit: return L"和音の上限";
    case PlaceResult::StackLimit: return L"これ以上重ねられない";
    case PlaceResult::NoMerge: return L"同じ音符の上には動かせない";
    }
    return L"?";
}

const wchar_t* ResultName(PlaceResult r)
{
    switch (r) {
    case PlaceResult::Ok: return L"Ok";
    case PlaceResult::Stack: return L"Stack";
    case PlaceResult::SameSlot: return L"SameSlot";
    case PlaceResult::NotFound: return L"NotFound";
    case PlaceResult::BadNote: return L"BadNote";
    case PlaceResult::OutOfRange: return L"OutOfRange";
    case PlaceResult::CrossBarEnd: return L"CrossBarEnd";
    case PlaceResult::PitchOccupied: return L"PitchOccupied";
    case PlaceResult::ChordLimit: return L"ChordLimit";
    case PlaceResult::StackLimit: return L"StackLimit";
    case PlaceResult::NoMerge: return L"NoMerge";
    }
    return L"?";
}

}  // namespace ScoreRules
