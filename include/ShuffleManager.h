#pragma once
#include <vector>
#include <set>
#include "song.h"
#include "PlaybackQueue.h"
#include <random>
#include <algorithm>

class ShuffleManager
{
private:
    std::vector<const Song *> shuffle_list;
    std::set<int> playedSongID;
    size_t shuffle_index;

public:
    ShuffleManager() : shuffle_index(0) {}
    void shuffle(const PlaybackQueue &queue);
    const Song *displlayShuffle();
    const Song *getNextShuffle();
};