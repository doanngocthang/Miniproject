#pragma once
#include "song.h"
#include "PlaybackQueue.h"
#include "PlaybackHistory.h"
#include "PlayNextHistory.h"
#include "MusicLibarary.h"
#include "ShuffleManager.h"
#include <iostream>

class MusicPlayer
{
private:
    MusicLibrary library;
    PlaybackQueue queue;
    PlaybackHistory history;
    PlayNextHistory future;
    ShuffleManager shuffler;
    const Song *current_song;

public:
    MusicPlayer() : current_song(nullptr) {}

    void selectAndPlaySong(int songID);
    PlaybackQueue generateSmartPlaylist(const Song &startSong, const MusicLibrary &library, int maxSize);

    MusicLibrary &getLibrary() { return library; }
    const Song *getCurrentSong() const { return current_song; }
    PlaybackHistory &getHistory() { return history; }
    PlaybackQueue &getQueue() { return queue; }
    ShuffleManager &getShuffler() { return shuffler; }

    void loadLibrary(const std::string &filePath);
    void playNextInQueue();
    void playPreviousFromHistory();
    void addAlbumToQueue(const std::string &albumName);
    void shuffleQueue();
    void playNextShuffled();
    void findSongsByArtist(const std::string &artistName);
    void createSmartPlaylist(int startSongID);
    void removeSongFromQueue(int SongID);
    void displayQueue();
    void addSongToQueue(const Song *song);
};