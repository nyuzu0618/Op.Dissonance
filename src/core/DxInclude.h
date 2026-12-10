// DxLib を読み込む共通ヘッダー。DxLib.h は直接ではなく、これを通して読む。
#pragma once
#ifndef NOMINMAX
#define NOMINMAX  // Windows.h の min/max マクロを止める（std::min/max と衝突するため）
#endif
#include "DxLib.h"
