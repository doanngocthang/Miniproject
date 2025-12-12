#include <PlayNextHistory.h>

void PlayNextHistory::pushNext(const Song *song)
{
    song_next.push(song);
}

const Song *PlayNextHistory::playNextSong()
{
    if (song_next.empty())
    {
        return nullptr;
    }
    auto a = song_next.front();
    song_next.pop();
    return a;
}