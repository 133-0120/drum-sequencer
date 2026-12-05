#pragma once
#include <string>
#include <array>
#include <vector>

using Pattern = std::array<bool, 16>;
Pattern InsertPoints(const std::vector<int> &points);
std::vector<int> Readpoints();
std::string RenderPattern(const Pattern &pattern);