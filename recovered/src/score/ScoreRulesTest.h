// 復元ヘッダー（2026-12-10）: Release ビルド 2026-11-22 の PDB から型情報を書き戻したもの。
// 引数名・既定値・inline 関数・コメントは PDB に残らないため失われています。// +N はメンバーのオフセット。
#pragma once
#include <string>
#include <vector>

namespace ScoreRulesTest {

struct Result {  // sizeof 32
public:
    int passed;  // +0
    int failed;  // +4
    std::vector<std::wstring> lines;  // +8
};


Result Run();

}  // namespace ScoreRulesTest
