// 楽譜のデータ（レーン×小節×音符）と、ルールを通さない素の操作・問い合わせ。
// 宣言は recovered/src/score/Score.h（11/22 ビルドの PDB から復元）に合わせている。
// 引数の意味は復元に無いため推定（ScoreRules::Place の並び lane・bar・slot・pitch・length に合わせた）。
// 小節・マスは 0始まり。楽譜は最後の小節の次で最初の小節に戻る（ループ）。
#pragma once
#include <string>
#include <vector>

struct ScoreNote {
public:
    // 音高と長さが同じなら同じ種類（重ねられる）。
    bool SameKind(int pitch, int length) const;

    int id = 0;      // 1始まり。0 は無効
    int pitch = 0;   // 0=ド〜6=シ（Score::kPitches）
    int length = 1;  // マス数
    int start = 0;   // 小節内の開始マス
    int stack = 1;   // 重ね数（1始まり）
};

struct ScoreBar {
public:
    std::vector<ScoreNote> notes;  // start・pitch・id の順に並べる
};

struct ScoreLane {
public:
    std::vector<ScoreBar> bars;
};

struct SoundingNote {
public:
    const ScoreNote* note = nullptr;
    int bar = 0;     // 音符が置かれている小節
    int offset = 0;  // 音符の開始マスから何マス目か（0=鳴り始め）
};

struct NoteLocation {
public:
    int lane = -1;
    int bar = -1;
    int index = -1;  // ScoreBar::notes の添字
};

class Score {
public:
    // 空の楽譜を作る。
    void Reset(int lanes, int bars, int slotsPerBar);
    // 大きさはそのままで音符だけ消す。
    void ClearNotes();
    int LaneCount() const;
    int BarCount() const;
    int SlotsPerBar() const;
    int LoopSlots() const;  // 1周のマス数（小節数×1小節のマス数）
    bool ValidLane(int lane) const;
    bool ValidBar(int bar) const;
    bool ValidSlot(int slot) const;
    const ScoreBar& Bar(int lane, int bar) const;
    int NoteCount(int lane) const;
    int NoteCount() const;
    // noteBar に置かれた note が (bar, slot) を鳴らしているなら、開始マスからのずれ（0〜length-1）。
    // 鳴らしていなければ -1。小節をまたぐ・ループで先頭へ戻る分も数える。
    int CoverOffset(int noteBar, const ScoreNote& note, int bar, int slot) const;
    // (bar, slot) から steps マス進めた位置（ループする。steps は負でもよい）。
    void Advance(int bar, int slot, int steps, int& outBar, int& outSlot) const;
    // そのマスで鳴り始める音符。
    std::vector<ScoreNote const *> NotesStartingAt(int lane, int bar, int slot) const;
    // そのマスで鳴っている音符（伸ばし中・前の小節からまたいだ分を含む）。
    std::vector<SoundingNote> NotesSoundingAt(int lane, int bar, int slot) const;
    ScoreNote* Find(int id, NoteLocation* outLoc);
    const ScoreNote* Find(int id, NoteLocation* outLoc) const;
    std::vector<int> NoteIds(int lane) const;
    // ルールを確かめずに足す。返り値は新しい id（大きさ・値が使えなければ -1）。
    int AddNoteRaw(int lane, int bar, int slot, int pitch, int length, int stack);
    bool RemoveNoteRaw(int id);
    // 同じレーンの (bar, slot) へ動かす。音高・長さ・重ね数はそのまま。
    bool MoveNoteRaw(int id, int bar, int slot);
    bool SetStackRaw(int id, int stack);
    // 音符を変えるたびに増える。
    unsigned Revision() const;
    static const wchar_t* PitchName(int pitch);
    static int ParsePitch(const std::wstring& name);  // 読めなければ -1

    static const int kPitches;
private:
    std::vector<ScoreLane> lanes_;
    int slotsPerBar_ = 0;
    int nextId_ = 1;
    unsigned revision_ = 0;
};
