#include "16steps.h"
#include <iostream>
#include <string>
#include <array>
#include <sstream>
#include <vector>
#include <optional>

using Pattern = std::array<bool, 16>;

Pattern InsertPoints(const std::vector<int> &points)
{
    Pattern pattern{};

    for (int p : points)
    {
        pattern[p] = true;
    }

    return pattern;
}

std::optional<std::vector<int>> Readpoints()
{
    bool valid;
    int step;
    std::string line;
    std::vector<int> points;

    while (true)
    {
        valid = true;
        points.clear();

        std::cout << "ONにするステップを入力（例：1 5 9 13）:";
        if (!(std::getline(std::cin, line)))
        {
            std::cerr << "入力の取得に失敗しました。\n";
            return std::nullopt;
        }

        std::istringstream input(line);

        /*入力が空、空白のみの処理*/
        input >> std::ws;
        if (input.peek() == std::char_traits<char>::eof())
        {
            std::cerr << "入力が確認されませんでした。もう一度やり直してください。\n";
            continue;
        }

        while (input >> step)
        {
            if (step >= 1 && step <= 16)
            {
                points.push_back(step - 1);
            }
            else
            {
                valid = false;
            }
        }

        if (!input.eof())
        {
            std::cerr << "文字が入力されました。もう一度やり直してください。\n";
            continue;
        }

        if (valid)
            break;
        else
        {
            std::cerr << "有効な数字が入力されませんでした。もう一度やり直してください。\n";
        }
    }

    return points;
}

std::string RenderPattern(const Pattern &pattern)
{
    std::string steps = "[";

    for (int i = 0; i < 16; i++)
    {
        if (pattern[i] == true)
        {
            steps += "X";
        }
        else
        {
            steps += ".";
        }
    }
    steps += "]";

    return steps;
}
