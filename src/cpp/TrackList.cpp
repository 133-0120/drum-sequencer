#include "track.h"
#include "app_path.h"
#include "TrackList.h"
#include <vector>
#include <string>
#include <iostream>

std::vector<Track> TracksList::GetTracks() const
{
    std::vector<Track> my_tracks = tracks;
    return my_tracks;
}

bool TracksList::AddTrack(std::string track_name)
{
    std::string track_filename = track_name + ".wav";

    std::optional<fs::path> file_path = GetSoundPath(track_filename);
    if (!file_path)
    {
        std::cerr << "ファイルのパスの読み込みに失敗しました\n";
        return false;
    }

    tracks.emplace_back(track_name, (*file_path).string());

    return true;
}