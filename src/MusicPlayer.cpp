#include "MusicPlayer.h"

void MusicPlayer::loadLibrary(const std::string &filePath)
{
    library.loadSongsFromFile(filePath);
    library.displayAll();
}

void MusicPlayer::selectAndPlaySong(int songID)
{
    auto findsong = library.findSongByID(songID);
    if (!findsong)
    {
        std::cout << "Không tìm thấy bài hát ID " << songID << ".\n";
        return;
    }

    if (current_song)
    {
        history.pushPlayedSong(current_song);
    }
    current_song = findsong;
    queue.addSong(findsong);
    queue.setCurrentSong(findsong);

    std::cout << "Đang phát: ";
    current_song->display();
}
PlaybackQueue MusicPlayer::generateSmartPlaylist(const Song &startSong, const MusicLibrary &library, int maxSize)
{
    PlaybackQueue smartPlaylist;
    std::queue<const Song *> explore;
    std::set<int> addedID;

    explore.push(&startSong);
    addedID.insert(startSong.id);

    while (!explore.empty() && smartPlaylist.getSongList().size() < maxSize)
    {
        const Song *currentSong = explore.front();
        explore.pop();

        auto sameArtist = this->library.findSongByArtist(current_song->artist);
        for (const Song *a : sameArtist)
        {
            if (!addedID.count(a->id))
            {
                addedID.insert(a->id);
                explore.push(a);
                smartPlaylist.addSong(a);
            }
        }

        const auto &sameAlbum = library.getAllSongs();

        for (const auto &s : sameAlbum)
        {
            if (s->album == current_song->album && !addedID.count(s->id))
            {
                addedID.insert(s->id);
                explore.push(s.get());
                smartPlaylist.addSong(s.get());
            }
        }
    }
    return smartPlaylist;
}

void MusicPlayer::playNextInQueue()
{
    if (queue.getSongList().empty())
    {
        return;
    }
    queue.playNext();
    if (current_song)
    {
        history.pushPlayedSong(current_song);
    }
    current_song = queue.getCurrentSong();
    current_song->display();
}

void MusicPlayer::playPreviousFromHistory()
{
    auto prev = history.playPreviousSong();
    if (prev)
    {
        current_song = prev;
        current_song->display();
    }
    else
    {
        std::cout << " Chưa có lịch sử phát \n";
    }
}
void MusicPlayer::addAlbumToQueue(const std::string &AlbumName)
{
    queue.addAlbumToQueue(AlbumName, library);
    queue.displayQueue();
}
void MusicPlayer::shuffleQueue()
{
    shuffler.shuffle(queue);
    shuffler.displlayShuffle();
}

void MusicPlayer::playNextShuffled()
{
    if (current_song)
    {
        history.pushPlayedSong(current_song);
    }

    auto nextshuffer = shuffler.getNextShuffle();
    if (nextshuffer)
    {
        nextshuffer = current_song;
        current_song->display();
    }
    else
    {
        std::cout << " Shuffe chưa được tạo hoặc là đã ở cuối shuffle \n";
    }
}

void MusicPlayer::findSongsByArtist(const std::string &artist)
{
    std::cout << "--- Tìm kiếm theo tên tác giả ---\n";
    library.displayFindByArtist(artist);
}

void MusicPlayer::createSmartPlaylist(int startSongID)
{
    std::cout << "---Tạo smart playlist --- \n";
    auto startSong = library.findSongByID(startSongID);
    if (!startSong)
    {
        std::cout << "Không tìm thấy ID bài hát " << startSongID << std::endl;
        return;
    }

    PlaybackQueue smartlist = generateSmartPlaylist(*startSong, library, 5);
    smartlist.displayQueue();
}

void MusicPlayer::removeSongFromQueue(int ID)
{
    queue.removeSong(ID);
    queue.displayQueue();
}

void MusicPlayer::displayQueue()
{
    queue.displayQueue();
}

void MusicPlayer::addSongToQueue(const Song *song)
{
    queue.addSong(song);
}
