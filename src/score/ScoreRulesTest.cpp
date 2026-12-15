#include "score/ScoreRulesTest.h"
#include <algorithm>
#include "core/Text.h"
#include "score/ScoreRules.h"

// 手順は残っていないため、recovered/配置ルールのテスト項目.md の「確認すること」に合うように組んだ。
// 楽譜は 1小節 16マス。文言の「マスN」は 1始まり（コードのマスは 0始まり）。
namespace {

constexpr int kSlots = 16;
constexpr int kDo = 0, kRe = 1, kMi = 2, kFa = 3, kSo = 4, kLa = 5;

// 既定の設定（config.ini の [score] と同じ値をここで組み立てる）。
ScoreRuleSettings Base()
{
    ScoreRuleSettings r;
    r.lengths = { 1, 2, 4 };
    r.chordLimit = 3;
    r.chordCountsSustain = true;
    r.stackCountsForChord = false;
    r.maxStack = 0;
    r.allowCrossBar = false;
    r.moveCanMerge = true;
    return r;
}

Score Make(int bars)
{
    Score s;
    s.Reset(1, bars, kSlots);
    return s;
}

class Tester {
public:
    explicit Tester(ScoreRulesTest::Result& r) : r_(r) {}

    void Group(const wchar_t* name) { group_ = name; }

    void Check(bool ok, const std::wstring& what)
    {
        r_.lines.push_back((ok ? L"PASS  [" : L"FAIL  [") + group_ + L"] " + what);
        if (ok) ++r_.passed;
        else ++r_.failed;
    }

    // 判定結果が expected か。行の末尾に実際の結果を付ける。
    void Expect(const PlaceCheck& c, PlaceResult expected, const std::wstring& what)
    {
        Check(c.result == expected,
              what + L"（" + ScoreRules::ResultName(c.result) + L"：" + ScoreRules::Reason(c.result) + L"）");
    }

private:
    ScoreRulesTest::Result& r_;
    std::wstring group_;
};

int Place(Score& s, const ScoreRuleSettings& r, int bar, int slot, int pitch, int length, PlaceCheck* c = nullptr)
{
    PlaceCheck dummy;
    return ScoreRules::Place(s, r, 0, bar, slot, pitch, length, c ? c : &dummy);
}

bool HasPitch(const std::vector<SoundingNote>& v, int pitch)
{
    return std::any_of(v.begin(), v.end(), [pitch](const SoundingNote& n) { return n.note->pitch == pitch; });
}

void EmptyScore(Tester& t)
{
    t.Group(L"空の楽譜");
    const Score s = Make(1);
    const ScoreRuleSettings r = Base();
    bool all = true;
    for (int len : r.lengths) {
        for (const PlaceCheck& c : ScoreRules::CheckPlaceAllSlots(s, r, 0, 0, kDo, len)) {
            // 小節の終わりをはみ出すマスは除く
            if (c.slot + len <= kSlots && c.result != PlaceResult::Ok) all = false;
        }
    }
    t.Check(all, L"何もない楽譜にはどのマスにも置ける");
}

void PitchOccupied(Tester& t)
{
    t.Group(L"同じ音高の占有");
    Score s = Make(1);
    const ScoreRuleSettings r = Base();
    Place(s, r, 0, 0, kDo, 4);
    PlaceCheck c;
    Place(s, r, 0, 2, kDo, 1, &c);
    t.Expect(c, PlaceResult::PitchOccupied, L"長い音が伸びているマスに同じ音高は置けない");
    t.Check(std::wstring(ScoreRules::Reason(c.result)) == L"同じ音が鳴っている", L"理由は「同じ音が鳴っている」");
    Place(s, r, 0, 2, kRe, 1, &c);
    t.Expect(c, PlaceResult::Ok, L"違う音高なら置ける");
}

void ChordSustain(Tester& t)
{
    t.Group(L"和音の上限（伸ばし中を数える）");
    Score s = Make(1);
    const ScoreRuleSettings r = Base();
    Place(s, r, 0, 5, kDo, 4);  // マス6〜9
    Place(s, r, 0, 6, kRe, 4);  // マス7〜10
    Place(s, r, 0, 7, kMi, 2);  // マス8〜9
    PlaceCheck c;
    const int id = Place(s, r, 0, 8, kFa, 2, &c);
    t.Expect(c, PlaceResult::ChordLimit, L"伸ばし中の長音も数えて上限を超えると置けない");
    t.Check(c.bar == 0 && c.slot == 8, Text::Format(L"引っかかったマスが 9（%d）", c.slot + 1));
    t.Check(id < 0 && s.NoteCount() == 3, L"置けなかった音符は増えない");
}

void ChordNoSustain(Tester& t)
{
    t.Group(L"和音の上限（設定：伸ばし中を数えない）");
    Score s = Make(1);
    ScoreRuleSettings r = Base();
    r.chordCountsSustain = false;
    Place(s, r, 0, 0, kLa, 4);  // マス1〜4（伸ばし中は数えない）
    Place(s, r, 0, 1, kDo, 1);
    Place(s, r, 0, 1, kRe, 1);
    PlaceCheck c;
    Place(s, r, 0, 1, kMi, 1, &c);
    t.Expect(c, PlaceResult::Ok, L"伸ばし中のラは数えず、マス2 に3音まで置ける");
    Place(s, r, 0, 1, kFa, 1, &c);
    t.Expect(c, PlaceResult::ChordLimit, L"鳴り始めの音だけで上限を超えると置けない");
    t.Check(c.slot == 1 && c.voices == 4, Text::Format(L"引っかかったマスが 2・4音（%d・%d音）", c.slot + 1, c.voices));
}

void ChordLimit2(Tester& t)
{
    t.Group(L"和音の上限（設定：上限2）");
    Score s = Make(1);
    ScoreRuleSettings r = Base();
    r.chordLimit = 2;
    PlaceCheck c;
    Place(s, r, 0, 0, kDo, 1);
    Place(s, r, 0, 0, kMi, 1, &c);
    t.Expect(c, PlaceResult::Ok, L"2音までは置ける");
    Place(s, r, 0, 0, kSo, 1, &c);
    t.Expect(c, PlaceResult::ChordLimit, L"3音目は置けない");
    t.Check(c.voices == 3, Text::Format(L"音数は 3（%d）", c.voices));
}

void BarEnd(Tester& t)
{
    t.Group(L"小節末尾");
    Score s = Make(1);
    const ScoreRuleSettings r = Base();
    PlaceCheck c;
    Place(s, r, 0, 14, kDo, 4, &c);
    t.Expect(c, PlaceResult::CrossBarEnd, L"小節の終わりをはみ出す長音は置けない");
    Place(s, r, 0, 14, kDo, 2, &c);
    t.Expect(c, PlaceResult::Ok, L"小節の終わりちょうどまでなら置ける");
}

void BarEndAllowCross(Tester& t)
{
    t.Group(L"小節末尾（設定：またぎを許す）");
    Score s = Make(1);
    ScoreRuleSettings r = Base();
    r.allowCrossBar = true;
    PlaceCheck c;
    Place(s, r, 0, 14, kDo, 4, &c);  // マス15〜16 と、頭へ回ってマス1〜2
    t.Expect(c, PlaceResult::Ok, L"またぎを許すと小節の終わりをはみ出す長音を置ける");
    const std::vector<SoundingNote> v = s.NotesSoundingAt(0, 0, 0);
    t.Check(v.size() == 1 && v[0].note->pitch == kDo && v[0].offset == 2, L"マス1 でド（またいだ長音）が鳴っている");
    Place(s, r, 0, 1, kDo, 1, &c);
    t.Expect(c, PlaceResult::PitchOccupied, L"またいだ先のマス2 にドは置けない");
}

void BarEndTwoBars(Tester& t)
{
    t.Group(L"小節末尾（2小節の楽譜で、またぎを許す）");
    Score s = Make(2);
    ScoreRuleSettings r = Base();
    r.allowCrossBar = true;
    PlaceCheck c;
    Place(s, r, 0, 14, kDo, 4, &c);
    t.Expect(c, PlaceResult::Ok, L"小節1 の終わりから小節2 へまたいで置ける");
    const std::vector<SoundingNote> v = s.NotesSoundingAt(0, 1, 1);
    t.Check(v.size() == 1 && v[0].bar == 0 && v[0].offset == 3, L"小節2 のマス2 で小節1 のドが鳴っている");
    t.Check(s.NotesSoundingAt(0, 0, 0).empty(), L"小節1 のマス1 には回り込まない");
    Place(s, r, 1, 15, kMi, 2, &c);
    const std::vector<SoundingNote> w = s.NotesSoundingAt(0, 0, 0);
    t.Check(c.result == PlaceResult::Ok && HasPitch(w, kMi), L"最後の小節からは小節1 の頭へ回る");
}

void StackSame(Tester& t)
{
    t.Group(L"重ね（同じ音符を同じマスへ）");
    Score s = Make(1);
    const ScoreRuleSettings r = Base();
    const int first = Place(s, r, 0, 0, kDo, 1);
    PlaceCheck c;
    const int id = Place(s, r, 0, 0, kDo, 1, &c);
    t.Expect(c, PlaceResult::Stack, L"同じ音符を同じマスへ置くと重ねる");
    const ScoreNote* n = s.Find(first, nullptr);
    t.Check(s.NoteCount() == 1 && n && n->stack == 2, L"置くと音符は増えず重ね数が2");
    t.Check(id == first && c.otherId == first && n && n->pitch == kDo, L"重ね先が既存のド");
    t.Check(std::wstring(ScoreRules::Reason(c.result)) == L"重ねて強化", L"理由は「重ねて強化」");
}

void StackNotChord(Tester& t)
{
    t.Group(L"重ねは和音の上限に数えない（仮）");
    Score s = Make(1);
    const ScoreRuleSettings r = Base();
    Place(s, r, 0, 0, kDo, 1);
    Place(s, r, 0, 0, kDo, 1);  // 重ね数2
    Place(s, r, 0, 0, kMi, 1);
    PlaceCheck c;
    Place(s, r, 0, 0, kSo, 1, &c);
    t.Expect(c, PlaceResult::Ok, L"既定では重ね数2のドも1音と数え、3音目を置ける");
}

void StackCountsChord(Tester& t)
{
    t.Group(L"重ねを和音の上限に数える（設定）");
    Score s = Make(1);
    ScoreRuleSettings r = Base();
    r.stackCountsForChord = true;
    Place(s, r, 0, 0, kDo, 1);
    Place(s, r, 0, 0, kDo, 1);  // 重ね数2
    PlaceCheck c;
    Place(s, r, 0, 0, kMi, 1, &c);
    t.Expect(c, PlaceResult::Ok, L"重ね数2のド＋ミで3音");
    Place(s, r, 0, 0, kSo, 1, &c);
    t.Expect(c, PlaceResult::ChordLimit, L"重ね数2の音符を2音と数え、ソは置けない");
    t.Check(c.voices == 4, Text::Format(L"音数は 4（%d）", c.voices));
}

void StackLimit(Tester& t)
{
    t.Group(L"重ね数の上限（設定：2）");
    Score s = Make(1);
    ScoreRuleSettings r = Base();
    r.maxStack = 2;
    const int id = Place(s, r, 0, 0, kDo, 1);
    Place(s, r, 0, 0, kDo, 1);
    PlaceCheck c;
    Place(s, r, 0, 0, kDo, 1, &c);
    t.Expect(c, PlaceResult::StackLimit, L"重ね数が2を超えると置けない");
    const ScoreNote* n = s.Find(id, nullptr);
    t.Check(n && n->stack == 2, L"重ね数は2のまま");
    t.Check(std::wstring(ScoreRules::Reason(c.result)) == L"これ以上重ねられない", L"理由は「これ以上重ねられない」");
}

void Move(Tester& t)
{
    t.Group(L"移動");
    Score s = Make(1);
    const ScoreRuleSettings r = Base();
    const int id = Place(s, r, 0, 0, kDo, 2);
    PlaceCheck c;
    const bool moved = ScoreRules::Move(s, r, id, 0, 4, &c);
    const ScoreNote* n = s.Find(id, nullptr);
    t.Check(moved && n && n->start == 4 && n->pitch == kDo && n->length == 2,
            L"動かすと開始マスだけ変わる（音高・長さはそのまま）");
    t.Expect(ScoreRules::CheckMove(s, r, id, 0, 4), PlaceResult::SameSlot, L"今と同じマスへは動かせない");
    t.Expect(ScoreRules::CheckMove(s, r, id + 100, 0, 0), PlaceResult::NotFound, L"無い音符は動かせない");
}

void MoveMerge(Tester& t)
{
    t.Group(L"移動して同じ音符に重ねる");
    Score s = Make(1);
    ScoreRuleSettings r = Base();
    const int target = Place(s, r, 0, 8, kSo, 1);
    const int mover = Place(s, r, 0, 2, kSo, 1);
    PlaceCheck c;
    const bool moved = ScoreRules::Move(s, r, mover, 0, 8, &c);
    const ScoreNote* n = s.Find(target, nullptr);
    t.Check(moved && c.result == PlaceResult::Stack && !s.Find(mover, nullptr) && n && n->stack == 2,
            L"動かした音符は消え、重ね先の重ね数が2");
    t.Check(c.otherId == target && n && n->start == 8 && n->pitch == kSo, L"重ね先がマス9のソ");

    Score s2 = Make(1);
    r.moveCanMerge = false;
    Place(s2, r, 0, 8, kSo, 1);
    const int mover2 = Place(s2, r, 0, 2, kSo, 1);
    const PlaceCheck c2 = ScoreRules::CheckMove(s2, r, mover2, 0, 8);
    t.Expect(c2, PlaceResult::NoMerge, L"move_merge=false なら同じ音符の上には動かせない");
}

void MoveChordLimit(Tester& t)
{
    t.Group(L"移動と和音の上限");
    Score s = Make(1);
    const ScoreRuleSettings r = Base();
    Place(s, r, 0, 4, kDo, 1);
    Place(s, r, 0, 4, kMi, 1);
    Place(s, r, 0, 4, kSo, 1);
    const int id = Place(s, r, 0, 0, kRe, 1);
    PlaceCheck c;
    const bool moved = ScoreRules::Move(s, r, id, 0, 4, &c);
    t.Expect(c, PlaceResult::ChordLimit, L"移動先で上限を超えるなら動かせない");
    const ScoreNote* n = s.Find(id, nullptr);
    t.Check(!moved && n && n->start == 0, L"動かせなかった音符は元のマスのまま");
}

void MoveLeaveChord(Tester& t)
{
    t.Group(L"移動で和音から抜ける");
    Score s = Make(1);
    const ScoreRuleSettings r = Base();
    Place(s, r, 0, 0, kDo, 1);
    const int mi = Place(s, r, 0, 0, kMi, 1);
    Place(s, r, 0, 0, kSo, 1);
    const bool moved = ScoreRules::Move(s, r, mi, 0, 2, nullptr);
    t.Check(moved && s.NotesSoundingAt(0, 0, 0).size() == 2, L"和音の1音を動かすと元のマスの音数が減る");
    PlaceCheck c;
    Place(s, r, 0, 0, kFa, 1, &c);
    t.Expect(c, PlaceResult::Ok, L"空いた分を置ける");
}

void MoveOtherBar(Tester& t)
{
    t.Group(L"移動（2小節の楽譜で別の小節へ）");
    Score s = Make(2);
    const ScoreRuleSettings r = Base();
    const int id = Place(s, r, 0, 0, kDo, 1);
    const bool moved = ScoreRules::Move(s, r, id, 1, 3, nullptr);
    NoteLocation loc;
    const ScoreNote* n = s.Find(id, &loc);
    t.Check(moved && n && loc.bar == 1 && n->start == 3, L"小節2へ移った");
    t.Check(s.Bar(0, 0).notes.empty(), L"小節1 からは消えた");
}

void SlotQuery(Tester& t)
{
    t.Group(L"マスごとの問い合わせ");
    Score s = Make(1);
    const ScoreRuleSettings r = Base();
    Place(s, r, 0, 0, kDo, 4);  // マス1〜4
    Place(s, r, 0, 2, kMi, 2);  // マス3〜4
    Place(s, r, 0, 3, kSo, 1);  // マス4
    const std::vector<SoundingNote> v = s.NotesSoundingAt(0, 0, 3);
    t.Check(v.size() == 3 && HasPitch(v, kDo) && HasPitch(v, kMi) && HasPitch(v, kSo),
            L"マス4 で鳴っているのは ド・ミ・ソ の3つ");
    const std::vector<const ScoreNote*> st = s.NotesStartingAt(0, 0, 2);
    t.Check(st.size() == 1 && st[0]->pitch == kMi, L"マス3 で鳴り始めるのはミだけ");
    t.Check(s.NotesSoundingAt(0, 0, 4).empty(), L"マス5 は何も鳴っていない");
}

}  // namespace

namespace ScoreRulesTest {

Result Run()
{
    Result result;
    result.lines.push_back(L"[ScoreRulesTest] 配置・移動ルールのテスト ----------------");
    Tester t(result);
    EmptyScore(t);
    PitchOccupied(t);
    ChordSustain(t);
    ChordNoSustain(t);
    ChordLimit2(t);
    BarEnd(t);
    BarEndAllowCross(t);
    BarEndTwoBars(t);
    StackSame(t);
    StackNotChord(t);
    StackCountsChord(t);
    StackLimit(t);
    Move(t);
    MoveMerge(t);
    MoveChordLimit(t);
    MoveLeaveChord(t);
    MoveOtherBar(t);
    SlotQuery(t);
    result.lines.push_back(Text::Format(L"結果：%d 件中 %d 件 OK、%d 件 NG",
                                        result.passed + result.failed, result.passed, result.failed));
    return result;
}

}  // namespace ScoreRulesTest
