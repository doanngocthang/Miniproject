#pragma once

#include <stack>
#include "song.h"

class PlaybackHistory
{
private:
    std::stack<const Song *> playedSong;

public:
    void pushPlayedSong(const Song *song);

    const Song *playPreviousSong();
};