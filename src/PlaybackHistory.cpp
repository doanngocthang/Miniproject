#include "PlaybackHistory.h"

void PlaybackHistory::pushPlayedSong(const Song *song)
{
    playedSong.push(song);
}

const Song *PlaybackHistory::playPreviousSong()
{
    if (playedSong.empty())
    {
        return nullptr;
    }
    auto a = playedSong.top();
    playedSong.pop();
    return a;
}