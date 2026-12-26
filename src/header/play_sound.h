#pragma once
#include "miniaudio.h"
#include "16steps.h"
#include "track.h"

bool InitEngine(ma_engine &engine);
int CalcOneStep(int bpm);
void PlayPattern(ma_engine &engine, const Pattern &pattern, int one_step);
void PlaySounds(ma_engine &engine, const std::vector<Track> &tracks, int one_step);