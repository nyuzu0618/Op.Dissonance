// 拍の長さ（BPM・マス数）と、拍イベントの型。
// 宣言は recovered/src/audio/BeatTypes.h（11/22 ビルドの PDB から復元）に合わせている。
#pragma once
#include "core/Config.h"

// 1拍 = slotsPerBeat マス、1小節 = beatsPerBar 拍、1ループ = barsPerLoop 小節。
// 既定（BPM120・4・4・1）で 1マス 125ms、1小節 16マス = 2000ms。
struct BeatTiming {
public:
    int SlotsPerBar() const;
    double SlotMs() const;
    double BarMs() const;
    double LoopMs() const;
    // [audio] bpm と [beat] slots_per_beat・beats_per_bar・bars_per_loop を読む。
    static BeatTiming FromConfig(const IniFile& ini);

    double bpm = 120.0;
    int slotsPerBeat = 4;
    int beatsPerBar = 4;
    int barsPerLoop = 1;
};

enum class BeatEventType {
    Slot = 0,     // 毎マス
    OnBeat = 1,   // 表拍
    OffBeat = 2,  // 裏拍
    BarHead = 3,  // 小節頭
    Count = 4,
};

struct BeatEvent {
public:
    // 小節内のマス番号（1始まり。on_beats = 1,5,9,13 と同じ数え方）
    int SlotNo() const;

    BeatEventType type = BeatEventType::Slot;
    long long globalSlot = 0;  // 再生開始からの通しのマス（0始まり）
    long long bar = 0;         // 通しの小節（0始まり）
    int slot = 0;              // 小節内のマス（0始まり）
    double slotStartMs = 0.0;  // そのマスの開始時刻（songMs 基準）
    double lateMs = 0.0;       // そのマスの開始からの遅れ
    bool catchUp = false;      // 追いつきで出たか
};
