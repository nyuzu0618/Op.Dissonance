// 復元ヘッダー（2026-12-10）: Release ビルド 2026-11-22 の PDB から型情報を書き戻したもの。
// 引数名・既定値・inline 関数・コメントは PDB に残らないため失われています。// +N はメンバーのオフセット。
#pragma once
#include <string>
#include <vector>

struct ScoreNote {  // sizeof 20
public:
    bool SameKind(int, int) const;

    int id;  // +0
    int pitch;  // +4
    int length;  // +8
    int start;  // +12
    int stack;  // +16
};

struct ScoreBar {  // sizeof 24
public:
    std::vector<ScoreNote> notes;  // +0
};

struct ScoreLane {  // sizeof 24
public:
    std::vector<ScoreBar> bars;  // +0
};

struct SoundingNote {  // sizeof 16
public:
    const ScoreNote* note;  // +0
    int bar;  // +8
    int offset;  // +12
};

struct NoteLocation {  // sizeof 12
public:
    int lane;  // +0
    int bar;  // +4
    int index;  // +8
};

class Score {  // sizeof 40
public:
    void Reset(int, int, int);
    void ClearNotes();
    int LaneCount() const;
    int BarCount() const;
    int SlotsPerBar() const;
    int LoopSlots() const;
    bool ValidLane(int) const;
    bool ValidBar(int) const;
    bool ValidSlot(int) const;
    const ScoreBar& Bar(int, int) const;
    int NoteCount(int) const;
    int NoteCount() const;
    int CoverOffset(int, const ScoreNote&, int, int) const;
    void Advance(int, int, int, int&, int&) const;
    std::vector<ScoreNote const *> NotesStartingAt(int, int, int) const;
    std::vector<SoundingNote> NotesSoundingAt(int, int, int) const;
    ScoreNote* Find(int, NoteLocation*);
    const ScoreNote* Find(int, NoteLocation*) const;
    std::vector<int> NoteIds(int) const;
    int AddNoteRaw(int, int, int, int, int, int);
    bool RemoveNoteRaw(int);
    bool MoveNoteRaw(int, int, int);
    bool SetStackRaw(int, int);
    unsigned Revision() const;
    static const wchar_t* PitchName(int);
    static int ParsePitch(const std::wstring&);

    static const int kPitches;
private:
    std::vector<ScoreLane> lanes_;  // +0
    int slotsPerBar_;  // +24
    int nextId_;  // +28
    unsigned revision_;  // +32
};
