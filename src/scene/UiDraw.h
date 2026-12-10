// シーンの UI 描画の共通処理（文字・背景）。
// 復元では中身がすべて inline 化されていて関数名が無いため、名前はここで決めた。
// 文字列はワイド文字で受け取り、DxLib（マルチバイト版）に渡す前に ANSI に変える。
#pragma once
#include <string>
#include "scene/Scene.h"

namespace UiDraw {

// ワイド文字列を ANSI（CP_ACP）に変える。
std::string ToAnsi(const wchar_t* s);

// 内部画面全体を塗る。
void Background(const GameContext& ctx, unsigned int color);
// 左上 (x, y) に文字を描く。
void Text(const GameContext& ctx, int x, int y, const wchar_t* s, unsigned int color);
// 横中央に文字を描く。
void TextCentered(const GameContext& ctx, int y, const wchar_t* s, unsigned int color);
// 文字の幅（ピクセル）。
int TextWidth(const GameContext& ctx, const wchar_t* s);
// 1行の高さ（ピクセル）。
int LineHeight(const GameContext& ctx);

// よく使う色
unsigned int White();
unsigned int Gray();
unsigned int Highlight();

}  // namespace UiDraw
