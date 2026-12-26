#pragma once
#include <string>
#include <filesystem>
#include <optional>

namespace fs = std::filesystem;

std::wstring GetCurrentExePath();
std::optional<fs::path> GetSoundPath(std::string filename);