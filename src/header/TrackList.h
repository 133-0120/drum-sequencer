#pragma once
#include "track.h"
#include <vector>
#include <string>

class TracksList
{
private:
    std::vector<Track> tracks;

public:
    std::vector<Track> GetTracks() const;
    bool AddTrack(std::string track_name);
};