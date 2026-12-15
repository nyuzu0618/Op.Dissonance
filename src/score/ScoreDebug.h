// 楽譜まわりのデバッグ用の処理。
// 宣言は recovered/src/score/ScoreDebug.h（11/22 ビルドの PDB から復元）に合わせている。
#pragma once
#include "score/ScoreRulesTest.h"

namespace ScoreDebug {

// 配置ルールのテストを流し、各行を Log.txt（AppLogAdd）に出す。
ScoreRulesTest::Result RunRulesTestToLog();

}  // namespace ScoreDebug
