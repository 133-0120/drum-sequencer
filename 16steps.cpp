#include <iostream>
#include <string>
#include <array>
#include <sstream>
#include <vector>

using Pattern = std::array<bool, 16>;

Pattern InsertPoints(std::vector<int> points)
{
    Pattern pattern{};
    int point;

    for (int i = 0; i < points.size(); i++)
    {
        point = points[i];
        pattern[point] = true;
    }

    return pattern;
}

std::vector<int> Readpoints()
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
        std::getline(std::cin, line);
        std::istringstream input(line);

        /*入力が空、空白のみの処理*/
        input >> std::ws;
        if (input.peek() == std::char_traits<char>::eof())
        {
            std::cout << "入力が確認されませんでした。もう一度やり直してください。\n";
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
            std::cout << "文字が入力されました。もう一度やり直してください。\n";
            continue;
        }

        if (valid)
            break;
        else
        {
            std::cout << "有効な数字が入力されませんでした。もう一度やり直してください。\n";
        }
    }

    return points;
}

std::string RenderPattern(Pattern pattern)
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

int main()
{
    Pattern pattern;
    std::string steps;
    std::vector<int> points;

    points = Readpoints();

    pattern = InsertPoints(points);
    steps = RenderPattern(pattern);

    std::cout << steps << "\n";

    return 0;
}