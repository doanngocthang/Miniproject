#include "PlaybackQueue.h"

// PlaybackQueue::PlaybackQueue() : current(queue.end()) {}
void PlaybackQueue::addSong(const Song *song)
{
    if (!song)
        return;
    bool wasEmpty = queue.empty();
    queue.push_back(song);
    if (wasEmpty)
    {
        current = queue.begin();
    }
}

void PlaybackQueue::removeSong(int id)
{
    for (auto it = queue.begin(); it != queue.end();) // lặp từ đầu queue cho đến cuối quueue
    {
        if ((*it)->id == id)
        {
            if (it == current)
            {
                it = queue.erase(it);
                current = it;
            }
            else
            {
                it = queue.erase(it);
            }
        }
        else
        {
            ++it; // tăng lên sau mỗi vòng
        }
    }

    if (queue.empty())
        current = queue.end();
    else if (current == queue.end())
        current = queue.begin();
}

const Song *PlaybackQueue::getCurrentSong() const
{
    if (queue.empty() || current == queue.end()) // nếu queue rỗng hoặc là iterator trỏ đến sau phần từ cuối cùng của queue
    {
        std::cout << "Queue rỗng!\n";
        return nullptr;
    }
    return *current;
}

void PlaybackQueue::playNext()
{
    if (queue.empty()) // nểu rỗng thì thoát ngay lâọ tức
        return;
    ++current;                  // iterator đc tăng lên 1 tức sang bài kế tiếp
    if (current == queue.end()) // nếu hiện iterator đang ở sau phần tử cuối, tức đã phát hết playlist thì đặt nó về lại ban đầu
    {
        current = queue.begin();
    }
}

const Song *PlaybackQueue::getNextSong()
{
    if (queue.empty() || current == queue.end()) // nếu queue rỗng hoặc là iterator trỏ đến sau phần từ cuối cùng của queue
    {
        std::cout << "Queue rỗng!\n";
        return nullptr;
    }
    auto next = current;
    ++next;
    if (next == queue.end())
    {
        next = queue.begin();
    }
    return *next;
}

void PlaybackQueue::displayQueue() const
{
    std::cout << "--- Playback Queue ---\n";
    for (const auto &s : queue)
        s->display();
}

void PlaybackQueue::addAlbumToQueue(const std::string &albumName, const MusicLibrary &library)
{
    const auto &allSongs = library.getAllSongs();
    bool wasEmpty = queue.empty();
    for (const auto &s : allSongs) // dùng for-each lọc từng phần tử
        if (s->album == albumName)
        {
            queue.push_back(s.get());
        } // nếu là tên album thì push_back vào queue

    if (wasEmpty && !queue.empty())
    {
        current = queue.begin();
    } // kiểm trả nếu rống thì đặt lại vị trí iterator về ban đầu
}

const std::list<const Song *> &PlaybackQueue::getSongList() const // trả về toàn bộ dữ liệu trong struct để phục vụ cho hàm add mọi dữ liệu vào queue
{
    return queue;
}

bool PlaybackQueue::setCurrentSong(const Song *song)
{
    if (!song)
        return false;

    // Lặp qua danh sách (list) để tìm con trỏ bài hát khớp
    for (auto it = queue.begin(); it != queue.end(); ++it)
    {
        if ((*it)->id == song->id)
        {
            // Đã tìm thấy! Đặt iterator 'current' trỏ đến vị trí này
            current = it;
            return true;
        }
    }

    return false;
}