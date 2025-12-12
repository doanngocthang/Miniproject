#pragma once
#include <iostream>
#include <vector>
#include <map>
#include <unordered_map>
#include <memory>
#include "song.h"

class MusicLibrary
{
private:
    std::vector<std::unique_ptr<Song>> songs;
    std::unordered_map<int, Song *> songIndexByID;
    std::map<std::string, Song *> songIndexByTitle;
    std::unordered_map<std::string, std::vector<Song *>> artistIndex;

public:
    void loadSongsFromFile(const std::string &filename);
    void addSong(const Song &song);

    void displayAll() const;

    const std::vector<std::unique_ptr<Song>> &getAllSongs() const;

    Song *findSongByID(int id);

    Song *findSongByTitle(std::string title);

    std::vector<const Song *> findSongByArtist(std::string artist);

    void displayFindByArtist(const std::string &artist);
};