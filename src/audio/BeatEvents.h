// BeatClock が出した新しいマスごとに、マス・表拍・裏拍・小節頭のイベントを登録先へ配る。
// 宣言は recovered/src/audio/BeatEvents.h（11/22 ビルドの PDB から復元）に合わせている。
#pragma once
#include <functional>
#include <vector>
#include "audio/BeatTypes.h"
class BeatClock;

class BeatEvents {
public:
    struct Entry {
    public:
        int id = 0;
        BeatEventType type = BeatEventType::Slot;
        std::function<void(const BeatEvent&)> handler;
        bool alive = true;  // false なら配らない（配り終えてから消す）
    };
    // [beat] on_beats・off_beats を読む（1始まりのマス番号。既定 1,5,9,13 と 3,7,11,15）
    void Configure(const IniFile& ini, const BeatTiming& timing);
    // 戻り値は Unsubscribe に渡す id（1以上）
    int Subscribe(BeatEventType type, std::function<void(const BeatEvent&)> handler);
    void Unsubscribe(int id);
    void Clear();
    // clock.NewSlots() の各マスについて Slot → OnBeat か OffBeat → 小節頭なら BarHead の順に配る
    void Dispatch(const BeatClock& clock);
    // slotNo は小節内のマス番号（1始まり。BeatEvent::SlotNo() と同じ）
    bool IsOnBeat(int slotNo) const;
    bool IsOffBeat(int slotNo) const;
private:
    void Fire(BeatEvent ev, BeatEventType type);

    std::vector<BeatEvents::Entry> entries_;
    int nextId_ = 1;
    bool dispatching_ = false;
    std::vector<bool> onBeat_;   // [slotNo - 1]
    std::vector<bool> offBeat_;  // [slotNo - 1]
};
