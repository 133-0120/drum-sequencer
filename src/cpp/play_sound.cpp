#include "miniaudio.h"
#include "play_sound.h"
#include <iostream>
#include <thread>
#include <chrono>

const int BPM = 120;

bool init_engine(ma_engine &engine)
{
    if (ma_engine_init(nullptr, &engine) != MA_SUCCESS)
    {
        std::cerr << "エンジンの初期化に失敗しました\n";
        return false;
    }

    return true;
}

void play_sound(ma_engine &engine, const Pattern &pattern)
{
    std::cout << "音源を再生しています...\n";

    for (bool on : pattern)
    {
        if (on)
        {
            ma_engine_play_sound(&engine, "../sound/snare.wav", nullptr);
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(125));
    }

    std::cout << "Enter キーで終了\n";

    std::cin.get(); /*Entrerが押される(この文字に改行が入る)まで待つ*/
}
