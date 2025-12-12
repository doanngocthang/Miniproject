#pragma once
#include <iostream>
#include <list>
#include "song.h"
#include "MusicLibarary.h"
class PlaybackQueue
{
private:
    std::list<const Song *> queue;
    std::list<const Song *>::iterator current;

public:
    PlaybackQueue() : current(queue.end())
    {
    }

    void addSong(const Song *song);

    void removeSong(int id);

    const Song *getCurrentSong() const;

    void playNext();

    const Song *getNextSong();

    void displayQueue() const;

    void addAlbumToQueue(const std::string &albumName, const MusicLibrary &library);

    const std::list<const Song *> &getSongList() const; // trả về toàn bộ dữ liệu trong struct để phục vụ cho hàm add mọi dữ liệu vào queue

    bool setCurrentSong(const Song *song);
};