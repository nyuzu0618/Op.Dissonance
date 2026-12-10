// 作業フォルダーの基準（data/ assets/ log/ の場所）を決める。
// 宣言は recovered/src/core/Paths.h に合わせている。元の版で inline 化されて
// 名前が残らなかった取得関数は、ここで新しく決めた（Root/Data/Assets/Log）。
#pragma once
#include <filesystem>

namespace Paths {

// exe の場所から上の階層へ data/config.ini を探し、見つかったフォルダーを基準にする。
// 見つかれば作業フォルダー（カレントディレクトリ）もそこへ移す。
// 見つからなければ exe のフォルダーを基準にして false を返す。
bool Init();

const std::filesystem::path& Root();                 // 基準フォルダー
std::filesystem::path Data(const std::filesystem::path& name = {});    // Root()/data/name
std::filesystem::path Assets(const std::filesystem::path& name = {});  // Root()/assets/name
std::filesystem::path Log(const std::filesystem::path& name = {});     // Root()/log/name
std::filesystem::path ConfigFile();                  // Root()/data/config.ini

}  // namespace Paths
