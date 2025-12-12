#pragma once
#include "song.h"
#include <queue>

class PlayNextHistory
{
private:
    std::queue<const Song *> song_next;

public:
    void pushNext(const Song *song);
    const Song *playNextSong();
};