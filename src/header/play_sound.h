#pragma once
#include "miniaudio.h"
#include "16steps.h"
#include "track.h"

bool init_engine(ma_engine &engine);
int calcOneStep(int bpm);
void play_sound(ma_engine &engine, const Pattern &pattern, int one_step);
void play_sounds(ma_engine &engine, const std::vector<Track> &tracks, int one_step);