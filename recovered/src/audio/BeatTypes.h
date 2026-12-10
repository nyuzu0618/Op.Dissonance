// 復元ヘッダー（2026-12-10）: Release ビルド 2026-11-22 の PDB から型情報を書き戻したもの。
// 引数名・既定値・inline 関数・コメントは PDB に残らないため失われています。// +N はメンバーのオフセット。
#pragma once
#include "core/Config.h"

struct BeatTiming {  // sizeof 24
public:
    int SlotsPerBar() const;
    double SlotMs() const;
    double BarMs() const;
    double LoopMs() const;
    static BeatTiming FromConfig(const IniFile&);

    double bpm;  // +0
    int slotsPerBeat;  // +8
    int beatsPerBar;  // +12
    int barsPerLoop;  // +16
};

enum class BeatEventType {
    Slot = 0,
    OnBeat = 1,
    OffBeat = 2,
    BarHead = 3,
    Count = 4,
};

struct BeatEvent {  // sizeof 56
public:
    int SlotNo() const;

    BeatEventType type;  // +0
    long long globalSlot;  // +8
    long long bar;  // +16
    int slot;  // +24
    double slotStartMs;  // +32
    double lateMs;  // +40
    bool catchUp;  // +48
};
