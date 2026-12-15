// 配置ルールのテスト（recovered/配置ルールのテスト項目.md の18グループ）。
// 宣言は recovered/src/score/ScoreRulesTest.h（11/22 ビルドの PDB から復元）に合わせている。
// 設定ファイルには頼らず、テストの中で ScoreRuleSettings を組み立てる。
#pragma once
#include <string>
#include <vector>

namespace ScoreRulesTest {

struct Result {
public:
    int passed = 0;
    int failed = 0;
    std::vector<std::wstring> lines;  // 見出し・PASS/FAIL の各行・結果の行（ログにそのまま出す）
};

Result Run();

}  // namespace ScoreRulesTest
