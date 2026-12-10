// 復元ヘッダー（2026-12-10）: Release ビルド 2026-11-22 の PDB から型情報を書き戻したもの。
// 引数名・既定値・inline 関数・コメントは PDB に残らないため失われています。// +N はメンバーのオフセット。
#pragma once
#include <array>
#include "score/ScorePlayer.h"
#include "audio/BeatClock.h"
#include "audio/BeatEvents.h"

class ScoreView {  // sizeof 264
public:
    struct Rgb {  // sizeof 12
    public:
        int r;  // +0
        int g;  // +4
        int b;  // +8
    };
    void Configure(const IniFile&);
    void Release();
    void Pulse(float);
    void Update(float);
    void Draw(const ScorePlayer&, const BeatClock&, const BeatEvents&, int, int, int);
    int X() const;
    int Y() const;
    int Width() const;
    int Height() const;
private:
    void Layout(int, int, int, int);
    void Render(const ScorePlayer&, const BeatClock&, const BeatEvents&);
    int CellX(int) const;
    int RowY(int) const;

    int lane_;  // +0
    int cellW_;  // +4
    int cellH_;  // +8
    int gap_;  // +12
    int beatGap_;  // +16
    int pad_;  // +20
    int labelW_;  // +24
    int labelGap_;  // +28
    int marginBottom_;  // +32
    int offsetX_;  // +36
    float flashMs_;  // +40
    float flashAmount_;  // +44
    float soundingAmount_;  // +48
    float idleDim_;  // +52
    int pulsePx_;  // +56
    float pulseDecay_;  // +60
    std::array<ScoreView::Rgb,7> colors_;  // +64
    ScoreView::Rgb panel_;  // +148
    ScoreView::Rgb border_;  // +160
    ScoreView::Rgb cell_;  // +172
    ScoreView::Rgb beatCell_;  // +184
    ScoreView::Rgb curCell_;  // +196
    int slots_;  // +208
    int slotsPerBeat_;  // +212
    int x_;  // +216
    int y_;  // +220
    int w_;  // +224
    int h_;  // +228
    int gx_;  // +232
    int gy_;  // +236
    int gridW_;  // +240
    int gridH_;  // +244
    int screen_;  // +248
    int screenW_;  // +252
    int screenH_;  // +256
    float pulse_;  // +260
};
