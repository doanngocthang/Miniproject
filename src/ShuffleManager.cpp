#include "ShuffleManager.h"

void ShuffleManager::shuffle(const PlaybackQueue &queue)
{
    const auto &songList = queue.getSongList();
    shuffle_list.reserve(songList.size());

    for (const Song *song : songList)
    {
        shuffle_list.push_back(song);
    }
    playedSongID.clear();
    shuffle_index = 0;

    std::random_device rd;
    std::mt19937 g(rd());
    std::shuffle(shuffle_list.begin(), shuffle_list.end(), g);
}

const Song *ShuffleManager::displlayShuffle()
{
    if (shuffle_list.empty())
    {
        std::cout << "Rỗng " << std::endl;
        return nullptr;
    }

    for (const auto &a : shuffle_list)
    {
        a->display();
    }
    return nullptr;
}

const Song *ShuffleManager::getNextShuffle()
{
    if (shuffle_list.empty())
    {
        std::cout << "Rỗng " << std::endl;
        return nullptr;
    }

    if (playedSongID.size() == shuffle_list.size())
    {
        playedSongID.clear();
        shuffle_index = 0;
    }

    if (shuffle_index > shuffle_list.size())
    {
        shuffle_index = 0;
    }

    int n = shuffle_list.size();

    while (n > 0)
    {
        if (shuffle_index > shuffle_list.size())
        {
            shuffle_index = 0;
        }

        const Song *nextsong = shuffle_list[shuffle_index];

        if (playedSongID.find(nextsong->id) == playedSongID.end())
        {
            playedSongID.insert(nextsong->id);
            shuffle_index++;
            return nextsong;
        }
        shuffle_index++;
        n--;
    }
    return nullptr;
}