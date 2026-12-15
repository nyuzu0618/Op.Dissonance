#include "audio/BeatEvents.h"

#include <algorithm>
#include <utility>

#include "audio/BeatClock.h"

namespace {

std::vector<bool> ToSlotFlags(const std::string& list, int slotsPerBar)
{
    std::vector<bool> flags(static_cast<size_t>(slotsPerBar > 0 ? slotsPerBar : 0), false);
    for (int no : ConfigParse::ToIntList(list)) {
        if (no >= 1 && no <= slotsPerBar) flags[static_cast<size_t>(no - 1)] = true;
    }
    return flags;
}

bool Flag(const std::vector<bool>& flags, int slotNo)
{
    return slotNo >= 1 && slotNo <= static_cast<int>(flags.size()) && flags[static_cast<size_t>(slotNo - 1)];
}

long long FloorDiv(long long a, long long b)
{
    long long q = a / b;
    if ((a % b != 0) && ((a < 0) != (b < 0))) --q;
    return q;
}

}  // namespace

void BeatEvents::Configure(const IniFile& ini, const BeatTiming& timing)
{
    const int per = timing.SlotsPerBar();
    onBeat_ = ToSlotFlags(ini.GetString("beat", "on_beats", "1,5,9,13"), per);
    offBeat_ = ToSlotFlags(ini.GetString("beat", "off_beats", "3,7,11,15"), per);
}

int BeatEvents::Subscribe(BeatEventType type, std::function<void(const BeatEvent&)> handler)
{
    Entry e;
    e.id = nextId_++;
    e.type = type;
    e.handler = std::move(handler);
    e.alive = true;
    entries_.push_back(std::move(e));
    return entries_.back().id;
}

void BeatEvents::Unsubscribe(int id)
{
    for (Entry& e : entries_) {
        if (e.id == id) e.alive = false;
    }
    if (!dispatching_) {
        std::erase_if(entries_, [](const Entry& e) { return !e.alive; });
    }
}

void BeatEvents::Clear()
{
    if (dispatching_) {
        for (Entry& e : entries_) e.alive = false;
    } else {
        entries_.clear();
    }
}

void BeatEvents::Dispatch(const BeatClock& clock)
{
    const std::vector<long long>& slots = clock.NewSlots();
    if (slots.empty()) return;

    const bool outer = !dispatching_;
    dispatching_ = true;

    const long long per = clock.Timing().SlotsPerBar();
    const double songMs = clock.SongMs();
    const long long last = slots.back();

    for (long long gs : slots) {
        BeatEvent ev;
        ev.globalSlot = gs;
        ev.bar = FloorDiv(gs, per);
        ev.slot = static_cast<int>(gs - ev.bar * per);
        ev.slotStartMs = clock.SlotStartMs(gs);
        ev.lateMs = songMs - ev.slotStartMs;
        ev.catchUp = (gs != last);  // 最後の1つ以外は、飛んだマスを後から出したもの

        Fire(ev, BeatEventType::Slot);
        const int no = ev.SlotNo();
        if (IsOnBeat(no)) {
            Fire(ev, BeatEventType::OnBeat);
        } else if (IsOffBeat(no)) {
            Fire(ev, BeatEventType::OffBeat);
        }
        if (ev.slot == 0) Fire(ev, BeatEventType::BarHead);
    }

    if (outer) {
        dispatching_ = false;
        std::erase_if(entries_, [](const Entry& e) { return !e.alive; });
    }
}

bool BeatEvents::IsOnBeat(int slotNo) const { return Flag(onBeat_, slotNo); }
bool BeatEvents::IsOffBeat(int slotNo) const { return Flag(offBeat_, slotNo); }

void BeatEvents::Fire(BeatEvent ev, BeatEventType type)
{
    ev.type = type;
    // 配っている途中で Subscribe されると entries_ が作り直されるので、
    // 開始時の数までを添字で回し、呼ぶ前に handler を写しておく
    const size_t n = entries_.size();
    for (size_t i = 0; i < n && i < entries_.size(); ++i) {
        if (!entries_[i].alive || entries_[i].type != type) continue;
        const std::function<void(const BeatEvent&)> h = entries_[i].handler;
        if (h) h(ev);
    }
}
