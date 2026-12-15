#include "score/Score.h"
#include <algorithm>

const int Score::kPitches = 7;

namespace {

const wchar_t* const kPitchNames[] = { L"ド", L"レ", L"ミ", L"ファ", L"ソ", L"ラ", L"シ" };

void SortNotes(ScoreBar& bar)
{
    std::stable_sort(bar.notes.begin(), bar.notes.end(), [](const ScoreNote& a, const ScoreNote& b) {
        if (a.start != b.start) return a.start < b.start;
        if (a.pitch != b.pitch) return a.pitch < b.pitch;
        return a.id < b.id;
    });
}

int PositiveMod(int v, int m)
{
    const int r = v % m;
    return r < 0 ? r + m : r;
}

}  // namespace

bool ScoreNote::SameKind(int p, int len) const
{
    return pitch == p && length == len;
}

void Score::Reset(int lanes, int bars, int slotsPerBar)
{
    lanes = std::max(0, lanes);
    bars = std::max(0, bars);
    slotsPerBar_ = std::max(0, slotsPerBar);
    lanes_.assign(static_cast<size_t>(lanes), ScoreLane{});
    for (ScoreLane& lane : lanes_) {
        lane.bars.assign(static_cast<size_t>(bars), ScoreBar{});
    }
    nextId_ = 1;
    ++revision_;
}

void Score::ClearNotes()
{
    for (ScoreLane& lane : lanes_) {
        for (ScoreBar& bar : lane.bars) {
            bar.notes.clear();
        }
    }
    ++revision_;
}

int Score::LaneCount() const { return static_cast<int>(lanes_.size()); }

int Score::BarCount() const
{
    return lanes_.empty() ? 0 : static_cast<int>(lanes_.front().bars.size());
}

int Score::SlotsPerBar() const { return slotsPerBar_; }

int Score::LoopSlots() const { return BarCount() * slotsPerBar_; }

bool Score::ValidLane(int lane) const { return lane >= 0 && lane < LaneCount(); }

bool Score::ValidBar(int bar) const { return bar >= 0 && bar < BarCount(); }

bool Score::ValidSlot(int slot) const { return slot >= 0 && slot < slotsPerBar_; }

const ScoreBar& Score::Bar(int lane, int bar) const
{
    static const ScoreBar kEmpty;
    if (!ValidLane(lane) || !ValidBar(bar)) return kEmpty;
    return lanes_[lane].bars[bar];
}

int Score::NoteCount(int lane) const
{
    if (!ValidLane(lane)) return 0;
    int n = 0;
    for (const ScoreBar& bar : lanes_[lane].bars) {
        n += static_cast<int>(bar.notes.size());
    }
    return n;
}

int Score::NoteCount() const
{
    int n = 0;
    for (int lane = 0; lane < LaneCount(); ++lane) {
        n += NoteCount(lane);
    }
    return n;
}

int Score::CoverOffset(int noteBar, const ScoreNote& note, int bar, int slot) const
{
    const int loop = LoopSlots();
    if (loop <= 0 || !ValidBar(noteBar) || !ValidBar(bar) || !ValidSlot(slot)) return -1;
    const int noteAbs = noteBar * slotsPerBar_ + note.start;
    const int target = bar * slotsPerBar_ + slot;
    const int offset = PositiveMod(target - noteAbs, loop);
    const int length = std::min(note.length, loop);  // 1周より長い音は1周で打ち切る
    return offset < length ? offset : -1;
}

void Score::Advance(int bar, int slot, int steps, int& outBar, int& outSlot) const
{
    const int loop = LoopSlots();
    if (loop <= 0) {
        outBar = 0;
        outSlot = 0;
        return;
    }
    const int abs = PositiveMod(bar * slotsPerBar_ + slot + steps, loop);
    outBar = abs / slotsPerBar_;
    outSlot = abs % slotsPerBar_;
}

std::vector<ScoreNote const *> Score::NotesStartingAt(int lane, int bar, int slot) const
{
    std::vector<const ScoreNote*> out;
    if (!ValidLane(lane) || !ValidBar(bar) || !ValidSlot(slot)) return out;
    for (const ScoreNote& note : lanes_[lane].bars[bar].notes) {
        if (note.start == slot) out.push_back(&note);
    }
    return out;
}

std::vector<SoundingNote> Score::NotesSoundingAt(int lane, int bar, int slot) const
{
    std::vector<SoundingNote> out;
    if (!ValidLane(lane) || !ValidBar(bar) || !ValidSlot(slot)) return out;
    const std::vector<ScoreBar>& bars = lanes_[lane].bars;
    for (int b = 0; b < static_cast<int>(bars.size()); ++b) {
        for (const ScoreNote& note : bars[b].notes) {
            const int offset = CoverOffset(b, note, bar, slot);
            if (offset >= 0) out.push_back(SoundingNote{ &note, b, offset });
        }
    }
    return out;
}

ScoreNote* Score::Find(int id, NoteLocation* outLoc)
{
    const Score& self = *this;
    return const_cast<ScoreNote*>(self.Find(id, outLoc));
}

const ScoreNote* Score::Find(int id, NoteLocation* outLoc) const
{
    if (id > 0) {
        for (int l = 0; l < LaneCount(); ++l) {
            const std::vector<ScoreBar>& bars = lanes_[l].bars;
            for (int b = 0; b < static_cast<int>(bars.size()); ++b) {
                const std::vector<ScoreNote>& notes = bars[b].notes;
                for (int i = 0; i < static_cast<int>(notes.size()); ++i) {
                    if (notes[i].id != id) continue;
                    if (outLoc) *outLoc = NoteLocation{ l, b, i };
                    return &notes[i];
                }
            }
        }
    }
    if (outLoc) *outLoc = NoteLocation{};
    return nullptr;
}

std::vector<int> Score::NoteIds(int lane) const
{
    std::vector<int> ids;
    if (!ValidLane(lane)) return ids;
    for (const ScoreBar& bar : lanes_[lane].bars) {
        for (const ScoreNote& note : bar.notes) {
            ids.push_back(note.id);
        }
    }
    return ids;
}

int Score::AddNoteRaw(int lane, int bar, int slot, int pitch, int length, int stack)
{
    if (!ValidLane(lane) || !ValidBar(bar) || !ValidSlot(slot)) return -1;
    if (pitch < 0 || pitch >= kPitches || length < 1 || stack < 1) return -1;
    ScoreNote note;
    note.id = nextId_++;
    note.pitch = pitch;
    note.length = length;
    note.start = slot;
    note.stack = stack;
    ScoreBar& target = lanes_[lane].bars[bar];
    target.notes.push_back(note);
    SortNotes(target);
    ++revision_;
    return note.id;
}

bool Score::RemoveNoteRaw(int id)
{
    NoteLocation loc;
    if (!Find(id, &loc)) return false;
    std::vector<ScoreNote>& notes = lanes_[loc.lane].bars[loc.bar].notes;
    notes.erase(notes.begin() + loc.index);
    ++revision_;
    return true;
}

bool Score::MoveNoteRaw(int id, int bar, int slot)
{
    if (!ValidBar(bar) || !ValidSlot(slot)) return false;
    NoteLocation loc;
    ScoreNote* found = Find(id, &loc);
    if (!found) return false;
    ScoreNote note = *found;
    note.start = slot;
    std::vector<ScoreNote>& from = lanes_[loc.lane].bars[loc.bar].notes;
    from.erase(from.begin() + loc.index);
    ScoreBar& target = lanes_[loc.lane].bars[bar];
    target.notes.push_back(note);
    SortNotes(target);
    ++revision_;
    return true;
}

bool Score::SetStackRaw(int id, int stack)
{
    if (stack < 1) return false;
    ScoreNote* note = Find(id, nullptr);
    if (!note) return false;
    note->stack = stack;
    ++revision_;
    return true;
}

unsigned Score::Revision() const { return revision_; }

const wchar_t* Score::PitchName(int pitch)
{
    if (pitch < 0 || pitch >= kPitches) return L"?";
    return kPitchNames[pitch];
}

int Score::ParsePitch(const std::wstring& name)
{
    for (int p = 0; p < kPitches; ++p) {
        if (name == kPitchNames[p]) return p;
    }
    return -1;
}
