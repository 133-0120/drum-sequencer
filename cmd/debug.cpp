#include "16steps.h"
#include "play_sound.h"
#include "miniaudio.h"
#include "track.h"
#include <iostream>
#include <sstream>

int main()
{
    int num;

    std::cout << "Select number: ";
    std::cin >> num;
    std::cin.ignore(); /*デバッグでの改行退避用*/

    if (num == 0)
    {
        Pattern pattern;
        std::string steps;
        std::optional<std::vector<int>> result;

        result = Readpoints();
        if (!result)
        {
            return 1;
        }

        pattern = InsertPoints(*result);
        steps = RenderPattern(pattern);

        std::cout << steps << "\n";

        return 0;
    }

    else if (num == 1)
    {
        Pattern pattern;
        std::optional<std::vector<int>> result;
        ma_engine engine;
        std::string line;
        int bpm, one_step;
        bool valid;

        std::cout << "BPM(テンポ)を入力：";

        if (!(std::getline(std::cin, line)))
        {
            std::cerr << "入力が確認されませんでした。数字を入力してください。\n";
            return 1;
        }

        std::istringstream input(line);

        if (!(input >> bpm))
        {
            std::cerr << "無効なBPM(テンポ)が入力されました。数字を入力してください。\n";
            return 1;
        }

        input >> std::ws;
        if (!input.eof())
        {
            std::cerr << "無効なBPM(テンポ)が入力されました。数字のみを入力してください。\n";
            return 1;
        }

        if (bpm <= 0)
        {
            std::cerr << "無効なBPM(テンポ)が入力されました。1以上の数字を入力してください。\n";
            return 1;
        }

        result = Readpoints();
        if (!result)
        {
            return 1;
        }
        pattern = InsertPoints(*result);

        valid = init_engine(engine);
        if (!valid)
        {
            return -1;
        }

        one_step = calcOneStep(bpm);
        play_sound(engine, pattern, one_step);

        ma_engine_uninit(&engine);
    }

    else if (num == 2)
    {
        std::vector<Track> tracks;
        std::string line;
        std::optional<std::vector<int>> result;
        ma_engine engine;
        int bpm, one_step;
        bool valid;

        tracks.emplace_back("snare", "../sound/snare.wav");
        tracks.emplace_back("kick", "../sound/kick.wav");
        tracks.emplace_back("hihat", "../sound/hihat.wav");

        std::cout << "BPM(テンポ)を入力：";

        if (!(std::getline(std::cin, line)))
        {
            std::cerr << "入力が確認されませんでした。数字を入力してください。\n";
            return 1;
        }

        std::istringstream input(line);

        if (!(input >> bpm))
        {
            std::cerr << "無効なBPM(テンポ)が入力されました。数字を入力してください。\n";
            return 1;
        }

        input >> std::ws;
        if (!input.eof())
        {
            std::cerr << "無効なBPM(テンポ)が入力されました。数字のみを入力してください。\n";
            return 1;
        }

        if (bpm <= 0)
        {
            std::cerr << "無効なBPM(テンポ)が入力されました。1以上の数字を入力してください。\n";
            return 1;
        }
        one_step = calcOneStep(bpm);

        for (Track &track : tracks)
        {
            std::cout << track.name + "のステップ\n";

            result = Readpoints();
            if (!result)
            {
                return 1;
            }

            track.pattern = InsertPoints(*result);
        }

        valid = init_engine(engine);
        if (!valid)
        {
            return -1;
        }

        play_sounds(engine, tracks, one_step);

        ma_engine_uninit(&engine);
    }

    else
    {
        std::cerr << "No number yet...\n";
    }

    return 0;
}
