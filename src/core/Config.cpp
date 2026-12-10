#include "core/Config.h"

#include <cctype>
#include <cerrno>
#include <climits>
#include <cmath>
#include <cstdlib>
#include <fstream>
#include <sstream>

namespace {

const std::string kEmpty;

std::string Trim(const std::string& s)
{
    size_t b = 0;
    size_t e = s.size();
    while (b < e && std::isspace(static_cast<unsigned char>(s[b]))) ++b;
    while (e > b && std::isspace(static_cast<unsigned char>(s[e - 1]))) --e;
    return s.substr(b, e - b);
}

std::string ToLower(std::string s)
{
    for (char& c : s) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    return s;
}

// ファイル全体を読み、先頭の UTF-8 BOM を取り除く。
bool ReadAll(const std::filesystem::path& path, std::string& out, std::string& error)
{
    std::ifstream f(path, std::ios::binary);
    if (!f) {
        error = "cannot open: " + path.string();
        return false;
    }
    std::ostringstream ss;
    ss << f.rdbuf();
    out = ss.str();
    if (out.size() >= 3 && out.compare(0, 3, "\xEF\xBB\xBF") == 0) out.erase(0, 3);
    return true;
}

// CSV を行と列に分ける。"..." 内の , と改行はそのまま値に入る。
std::vector<std::vector<std::string>> ParseCsv(const std::string& text)
{
    std::vector<std::vector<std::string>> rows;
    std::vector<std::string> row;
    std::string cell;
    bool quoted = false;
    bool cellStarted = false;

    auto endCell = [&] {
        row.push_back(Trim(cell));
        cell.clear();
        cellStarted = false;
    };
    auto endRow = [&] {
        endCell();
        // 空行（セル1つで空）は飛ばす
        if (!(row.size() == 1 && row[0].empty())) rows.push_back(std::move(row));
        row.clear();
    };

    for (size_t i = 0; i < text.size(); ++i) {
        const char c = text[i];
        if (quoted) {
            if (c == '"') {
                if (i + 1 < text.size() && text[i + 1] == '"') {
                    cell += '"';
                    ++i;
                } else {
                    quoted = false;
                }
            } else {
                cell += c;
            }
            continue;
        }
        if (c == '"' && !cellStarted) {
            quoted = true;
            cellStarted = true;
        } else if (c == ',') {
            endCell();
        } else if (c == '\r') {
            // \r\n は \n で処理する
        } else if (c == '\n') {
            endRow();
        } else {
            cell += c;
            if (!std::isspace(static_cast<unsigned char>(c))) cellStarted = true;
        }
    }
    if (!cell.empty() || !row.empty()) endRow();
    return rows;
}

}  // namespace

// ---------------------------------------------------------------- ConfigParse

namespace ConfigParse {

bool ToInt(const std::string& s, int& out)
{
    const std::string t = Trim(s);
    if (t.empty()) return false;
    errno = 0;
    char* end = nullptr;
    const long v = std::strtol(t.c_str(), &end, 10);
    if (end != t.c_str() + t.size() || errno == ERANGE) return false;
    if (v < INT_MIN || v > INT_MAX) return false;
    out = static_cast<int>(v);
    return true;
}

bool ToFloat(const std::string& s, float& out)
{
    const std::string t = Trim(s);
    if (t.empty()) return false;
    errno = 0;
    char* end = nullptr;
    const float v = std::strtof(t.c_str(), &end);
    if (end != t.c_str() + t.size() || errno == ERANGE || !std::isfinite(v)) return false;
    out = v;
    return true;
}

bool ToBool(const std::string& s, bool& out)
{
    const std::string t = ToLower(Trim(s));
    if (t == "true" || t == "1" || t == "yes" || t == "on") {
        out = true;
        return true;
    }
    if (t == "false" || t == "0" || t == "no" || t == "off") {
        out = false;
        return true;
    }
    return false;
}

std::vector<int> ToIntList(const std::string& s)
{
    std::vector<int> list;
    size_t start = 0;
    while (start <= s.size()) {
        size_t comma = s.find(',', start);
        if (comma == std::string::npos) comma = s.size();
        int v = 0;
        if (ToInt(s.substr(start, comma - start), v)) list.push_back(v);
        start = comma + 1;
    }
    return list;
}

}  // namespace ConfigParse

// ---------------------------------------------------------------- IniFile

bool IniFile::Load(const std::filesystem::path& path)
{
    Clear();
    path_ = path;

    std::string text;
    if (!ReadAll(path, text, error_)) return false;

    std::istringstream in(text);
    std::string line;
    std::string section;
    int lineNo = 0;
    while (std::getline(in, line)) {
        ++lineNo;
        const std::string t = Trim(line);
        if (t.empty() || t[0] == ';' || t[0] == '#') continue;

        if (t.front() == '[') {
            if (t.back() != ']') {
                error_ = path.string() + ":" + std::to_string(lineNo) + ": bad section line";
                continue;
            }
            section = Trim(t.substr(1, t.size() - 2));
            data_[section];
            continue;
        }

        const size_t eq = t.find('=');
        if (eq == std::string::npos) {
            error_ = path.string() + ":" + std::to_string(lineNo) + ": missing '='";
            continue;
        }
        const std::string key = Trim(t.substr(0, eq));
        if (key.empty()) continue;
        data_[section][key] = Trim(t.substr(eq + 1));
    }
    return true;
}

void IniFile::Clear()
{
    data_.clear();
    path_.clear();
    error_.clear();
}

bool IniFile::Has(const std::string& section, const std::string& key) const
{
    return Find(section, key) != nullptr;
}

std::string IniFile::GetString(const std::string& section, const std::string& key, const std::string& def) const
{
    const std::string* v = Find(section, key);
    return v ? *v : def;
}

int IniFile::GetInt(const std::string& section, const std::string& key, int def) const
{
    const std::string* v = Find(section, key);
    int out = def;
    return (v && ConfigParse::ToInt(*v, out)) ? out : def;
}

float IniFile::GetFloat(const std::string& section, const std::string& key, float def) const
{
    const std::string* v = Find(section, key);
    float out = def;
    return (v && ConfigParse::ToFloat(*v, out)) ? out : def;
}

bool IniFile::GetBool(const std::string& section, const std::string& key, bool def) const
{
    const std::string* v = Find(section, key);
    bool out = def;
    return (v && ConfigParse::ToBool(*v, out)) ? out : def;
}

const std::filesystem::path& IniFile::Path() const { return path_; }
const std::string& IniFile::LastError() const { return error_; }

const std::string* IniFile::Find(const std::string& section, const std::string& key) const
{
    const auto s = data_.find(section);
    if (s == data_.end()) return nullptr;
    const auto k = s->second.find(key);
    if (k == s->second.end()) return nullptr;
    return &k->second;
}

// ---------------------------------------------------------------- CsvTable

bool CsvTable::Load(const std::filesystem::path& path)
{
    header_.clear();
    rows_.clear();
    error_.clear();
    path_ = path;

    std::string text;
    if (!ReadAll(path, text, error_)) return false;

    auto rows = ParseCsv(text);
    if (rows.empty()) {
        error_ = "empty csv: " + path.string();
        return false;
    }
    header_ = std::move(rows.front());
    rows_.assign(std::make_move_iterator(rows.begin() + 1), std::make_move_iterator(rows.end()));
    return true;
}

int CsvTable::RowCount() const { return static_cast<int>(rows_.size()); }
int CsvTable::ColumnCount() const { return static_cast<int>(header_.size()); }
const std::vector<std::string>& CsvTable::Header() const { return header_; }

int CsvTable::ColumnIndex(const std::string& name) const
{
    for (size_t i = 0; i < header_.size(); ++i) {
        if (header_[i] == name) return static_cast<int>(i);
    }
    return -1;
}

const std::string& CsvTable::Get(int row, const std::string& column) const
{
    return Get(row, ColumnIndex(column));
}

const std::string& CsvTable::Get(int row, int column) const
{
    if (row < 0 || row >= RowCount() || column < 0) return kEmpty;
    const auto& r = rows_[static_cast<size_t>(row)];
    if (column >= static_cast<int>(r.size())) return kEmpty;
    return r[static_cast<size_t>(column)];
}

int CsvTable::GetInt(int row, const std::string& column, int def) const
{
    int out = def;
    return ConfigParse::ToInt(Get(row, column), out) ? out : def;
}

float CsvTable::GetFloat(int row, const std::string& column, float def) const
{
    float out = def;
    return ConfigParse::ToFloat(Get(row, column), out) ? out : def;
}

bool CsvTable::GetBool(int row, const std::string& column, bool def) const
{
    bool out = def;
    return ConfigParse::ToBool(Get(row, column), out) ? out : def;
}

const std::filesystem::path& CsvTable::Path() const { return path_; }
const std::string& CsvTable::LastError() const { return error_; }
