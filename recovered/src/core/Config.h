// 復元ヘッダー（2026-12-10）: Release ビルド 2026-11-22 の PDB から型情報を書き戻したもの。
// 引数名・既定値・inline 関数・コメントは PDB に残らないため失われています。// +N はメンバーのオフセット。
#pragma once
#include <filesystem>
#include <map>
#include <string>
#include <vector>

class IniFile {  // sizeof 80
public:
    bool Load(const std::filesystem::path&);
    void Clear();
    bool Has(const std::string&, const std::string&) const;
    std::string GetString(const std::string&, const std::string&, const std::string&) const;
    int GetInt(const std::string&, const std::string&, int) const;
    float GetFloat(const std::string&, const std::string&, float) const;
    bool GetBool(const std::string&, const std::string&, bool) const;
    const std::filesystem::path& Path() const;
    const std::string& LastError() const;
private:
    const std::string* Find(const std::string&, const std::string&) const;

    std::map<std::string,std::map<std::string,std::string>> data_;  // +0
    std::filesystem::path path_;  // +16
    std::string error_;  // +48
};

class CsvTable {  // sizeof 112
public:
    bool Load(const std::filesystem::path&);
    int RowCount() const;
    int ColumnCount() const;
    const std::vector<std::string>& Header() const;
    int ColumnIndex(const std::string&) const;
    const std::string& Get(int, const std::string&) const;
    const std::string& Get(int, int) const;
    int GetInt(int, const std::string&, int) const;
    float GetFloat(int, const std::string&, float) const;
    bool GetBool(int, const std::string&, bool) const;
    const std::filesystem::path& Path() const;
    const std::string& LastError() const;
private:
    std::vector<std::string> header_;  // +0
    std::vector<std::vector<std::string>> rows_;  // +24
    std::filesystem::path path_;  // +48
    std::string error_;  // +80
};

namespace ConfigParse {

bool ToInt(const std::string& s, int& out);
bool ToFloat(const std::string& s, float& out);
bool ToBool(const std::string& s, bool& out);
std::vector<int> ToIntList(const std::string& s);

}  // namespace ConfigParse
