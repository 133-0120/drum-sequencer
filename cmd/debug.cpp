#include "16steps.h"
#include "play_sound.h"
#include "track.h"
#include "app_path.h"
#include "TrackList.h"
#include "miniaudio.h"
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
        TrackList track_list;
        std::string line;
        std::optional<std::vector<int>> result;
        ma_engine engine;
        int bpm, one_step;
        bool valid;

        // ここは次のコミットで実装
        // std::cout << "トラックに入れたい音源を選択してください。\n";
        // while (1)
        // {
        //     std::cout << "soundファイルにある音源：";
        // }

        valid = track_list.AddTrack("snare");
        if (!valid)
        {
            return 1;
        }

        valid = track_list.AddTrack("kick");
        if (!valid)
        {
            return 1;
        }

        valid = track_list.AddTrack("hihat");
        if (!valid)
        {
            return 1;
        }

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

        std::vector<Track> current_tracks = track_list.GetTracks();

        for (Track &track : current_tracks)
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
            return 1;
        }

        play_sounds(engine, current_tracks, one_step);

        ma_engine_uninit(&engine);
    }

    else
    {
        std::cerr << "No number yet...\n";
    }

    return 0;
}
