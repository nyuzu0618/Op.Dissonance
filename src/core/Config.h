// 設定ファイル（ini）と表（CSV）の読み込み。
// 宣言は recovered/src/core/Config.h（11/22 ビルドの PDB から復元）に合わせている。
#pragma once
#include <filesystem>
#include <map>
#include <string>
#include <vector>

// [section] と key = value の ini。; か # で始まる行はコメント。
// キーが無い・値が壊れているときは、Get〜 の最後の引数（既定値）を返す。
class IniFile {
public:
    bool Load(const std::filesystem::path& path);
    void Clear();
    bool Has(const std::string& section, const std::string& key) const;
    std::string GetString(const std::string& section, const std::string& key, const std::string& def) const;
    int GetInt(const std::string& section, const std::string& key, int def) const;
    float GetFloat(const std::string& section, const std::string& key, float def) const;
    bool GetBool(const std::string& section, const std::string& key, bool def) const;
    const std::filesystem::path& Path() const;
    const std::string& LastError() const;
private:
    const std::string* Find(const std::string& section, const std::string& key) const;

    std::map<std::string, std::map<std::string, std::string>> data_;
    std::filesystem::path path_;
    std::string error_;
};

// 1行目を見出しとする CSV。"..." の囲みと "" のエスケープに対応する。
// 範囲外の行・列を Get したときは空文字列を返す。
class CsvTable {
public:
    bool Load(const std::filesystem::path& path);
    int RowCount() const;
    int ColumnCount() const;
    const std::vector<std::string>& Header() const;
    int ColumnIndex(const std::string& name) const;  // 無ければ -1
    const std::string& Get(int row, const std::string& column) const;
    const std::string& Get(int row, int column) const;
    int GetInt(int row, const std::string& column, int def) const;
    float GetFloat(int row, const std::string& column, float def) const;
    bool GetBool(int row, const std::string& column, bool def) const;
    const std::filesystem::path& Path() const;
    const std::string& LastError() const;
private:
    std::vector<std::string> header_;
    std::vector<std::vector<std::string>> rows_;
    std::filesystem::path path_;
    std::string error_;
};

namespace ConfigParse {

// 前後の空白は無視する。全体が数値として読めないときは false を返し、out は変えない。
bool ToInt(const std::string& s, int& out);
bool ToFloat(const std::string& s, float& out);
// true/false, 1/0, yes/no, on/off（大文字小文字は区別しない）
bool ToBool(const std::string& s, bool& out);
// "1,5,9,13" → {1,5,9,13}。読めない要素は飛ばす。
std::vector<int> ToIntList(const std::string& s);

}  // namespace ConfigParse
