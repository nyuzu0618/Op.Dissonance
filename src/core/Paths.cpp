#include "core/Paths.h"

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>

#include <system_error>
#include <vector>

namespace {

std::filesystem::path g_root;

std::filesystem::path ExeDir()
{
    std::vector<wchar_t> buf(MAX_PATH);
    for (;;) {
        const DWORD n = GetModuleFileNameW(nullptr, buf.data(), static_cast<DWORD>(buf.size()));
        if (n == 0) return std::filesystem::current_path();
        if (n < buf.size()) return std::filesystem::path(std::wstring(buf.data(), n)).parent_path();
        buf.resize(buf.size() * 2);
    }
}

bool HasConfig(const std::filesystem::path& dir)
{
    std::error_code ec;
    return std::filesystem::is_regular_file(dir / "data" / "config.ini", ec);
}

// dir から上の階層へ data/config.ini を探す。
bool FindUpward(std::filesystem::path dir, std::filesystem::path& found)
{
    for (;;) {
        if (HasConfig(dir)) {
            found = dir;
            return true;
        }
        const std::filesystem::path parent = dir.parent_path();
        if (parent.empty() || parent == dir) return false;
        dir = parent;
    }
}

}  // namespace

namespace Paths {

bool Init()
{
    const std::filesystem::path exeDir = ExeDir();
    std::filesystem::path found;
    bool ok = FindUpward(exeDir, found);
    if (!ok) {
        // VS からの起動などでカレントの方が近い場合に備えて、カレントからも探す
        std::error_code ec;
        const auto cur = std::filesystem::current_path(ec);
        if (!ec) ok = FindUpward(cur, found);
    }

    g_root = ok ? found : exeDir;
    std::error_code ec;
    g_root = std::filesystem::weakly_canonical(g_root, ec);
    if (ec) g_root = ok ? found : exeDir;
    if (ok) std::filesystem::current_path(g_root, ec);
    return ok;
}

const std::filesystem::path& Root() { return g_root; }

std::filesystem::path Data(const std::filesystem::path& name) { return g_root / "data" / name; }
std::filesystem::path Assets(const std::filesystem::path& name) { return g_root / "assets" / name; }
std::filesystem::path Log(const std::filesystem::path& name) { return g_root / "log" / name; }
std::filesystem::path ConfigFile() { return Data("config.ini"); }

}  // namespace Paths
