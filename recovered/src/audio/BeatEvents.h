// 復元ヘッダー（2026-12-10）: Release ビルド 2026-11-22 の PDB から型情報を書き戻したもの。
// 引数名・既定値・inline 関数・コメントは PDB に残らないため失われています。// +N はメンバーのオフセット。
#pragma once
#include <functional>
#include <vector>
#include "audio/BeatTypes.h"
class BeatClock;

class BeatEvents {  // sizeof 96
public:
    struct Entry {  // sizeof 80
    public:
        int id;  // +0
        BeatEventType type;  // +4
        std::function<void(const BeatEvent&)> handler;  // +8
        bool alive;  // +72
    };
    void Configure(const IniFile&, const BeatTiming&);
    int Subscribe(BeatEventType, std::function<void(const BeatEvent&)>);
    void Unsubscribe(int);
    void Clear();
    void Dispatch(const BeatClock&);
    bool IsOnBeat(int) const;
    bool IsOffBeat(int) const;
private:
    void Fire(BeatEvent, BeatEventType);

    std::vector<BeatEvents::Entry> entries_;  // +0
    int nextId_;  // +24
    bool dispatching_;  // +28
    std::vector<bool> onBeat_;  // +32
    std::vector<bool> offBeat_;  // +64
};
