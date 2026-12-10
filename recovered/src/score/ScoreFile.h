// 復元ヘッダー（2026-12-10）: Release ビルド 2026-11-22 の PDB から型情報を書き戻したもの。
// 引数名・既定値・inline 関数・コメントは PDB に残らないため失われています。// +N はメンバーのオフセット。
#pragma once
#include <filesystem>
#include <string>
#include <vector>
#include "score/Score.h"
#include "score/ScoreRules.h"

namespace ScoreFile {

bool LoadCsv(const std::filesystem::path& path, const ScoreRuleSettings& rules, Score& out, std::vector<std::wstring>& errors);

}  // namespace ScoreFile
