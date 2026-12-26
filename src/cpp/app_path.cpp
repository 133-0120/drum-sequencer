#include "app_path.h"
#include <windows.h>
#include <string>
#include <vector>
#include <filesystem>
#include <iostream>
#include <optional>

namespace fs = std::filesystem;

std::wstring GetCurrentExePath()
{
    std::vector<wchar_t> buffer(MAX_PATH);
    for (;;)
    {
        DWORD len = GetModuleFileNameW(nullptr, buffer.data(), static_cast<DWORD>(buffer.size())); // bufferのサイズに収まらなければ収まらない分のパスを切り捨てる
        if (len == 0)
        {
            return {};
        }
        if (len < buffer.size())
        {
            return std::wstring(buffer.data(), len);
        }
        buffer.resize(buffer.size() * 2); // 過ぎたらbufferのサイズを大きくする
    }
}

std::optional<fs::path> GetSoundPath(std::string filename)
{
    std::wstring exe_path = GetCurrentExePath();
    if (exe_path.empty())
    {
        std::cerr << ".exeファイルが読み込めませんでした。\n";
        return std::nullopt;
    }
    fs::path p = fs::path(exe_path).parent_path() / ".." / "sound" / filename;
    return p;
}