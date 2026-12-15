#include "audio/BeatTypes.h"

int BeatTiming::SlotsPerBar() const
{
    return slotsPerBeat * beatsPerBar;
}

double BeatTiming::SlotMs() const
{
    return 60000.0 / bpm / slotsPerBeat;
}

double BeatTiming::BarMs() const
{
    return SlotMs() * SlotsPerBar();
}

double BeatTiming::LoopMs() const
{
    return BarMs() * barsPerLoop;
}

BeatTiming BeatTiming::FromConfig(const IniFile& ini)
{
    BeatTiming t;
    const double bpm = ini.GetFloat("audio", "bpm", static_cast<float>(t.bpm));
    const int spb = ini.GetInt("beat", "slots_per_beat", t.slotsPerBeat);
    const int bpb = ini.GetInt("beat", "beats_per_bar", t.beatsPerBar);
    const int bpl = ini.GetInt("beat", "bars_per_loop", t.barsPerLoop);
    // 0 以下は割り算が壊れるので既定値のままにする
    if (bpm > 0.0) t.bpm = bpm;
    if (spb > 0) t.slotsPerBeat = spb;
    if (bpb > 0) t.beatsPerBar = bpb;
    if (bpl > 0) t.barsPerLoop = bpl;
    return t;
}

int BeatEvent::SlotNo() const
{
    return slot + 1;
}
