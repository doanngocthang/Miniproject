#include <iostream>
#include "MusicLibarary.h"
#include <fstream>
#include <string>
#include <sstream>
void MusicLibrary::loadSongsFromFile(const std::string &filename)
{
    std::ifstream file(filename); // Mở file để đọc
    if (!file.is_open())
    {
        std::cerr << "Lỗi: Không thể mở file " << filename << std::endl;
        return;
    }

    std::string line;
    // Đọc từng dòng trong file
    while (std::getline(file, line))
    {
        // Bỏ qua các dòng trống
        if (line.empty())
            continue;

        std::stringstream ss(line); // Dùng stringstream để tách chuỗi bằng dấu phẩy
        std::string segment;
        Song newSong;

        try
        {
            // 1. Đọc ID
            std::getline(ss, segment, ',');
            newSong.id = std::stoi(segment); // Chuyển string sang int

            // 2. Đọc Title
            std::getline(ss, segment, ',');
            newSong.title = segment;

            // 3. Đọc Artist
            std::getline(ss, segment, ',');
            newSong.artist = segment;

            // 4. Đọc Album
            std::getline(ss, segment, ',');
            newSong.album = segment;

            // 5. Đọc Duration
            std::getline(ss, segment, ',');
            newSong.duration = std::stod(segment); // Chuyển string sang double

            // Thêm bài hát vào thư viện
            this->addSong(newSong);
        }
        catch (const std::invalid_argument &e)
        {
            std::cerr << "Lỗi: Dữ liệu không hợp lệ trong file txt, dòng: " << line << std::endl;
        }
        catch (const std::out_of_range &e)
        {
            std::cerr << "Lỗi: Dữ liệu quá lớn trong file txt, dòng: " << line << std::endl;
        }
    }

    file.close();
    std::cout << "Đã tải thành công " << songs.size() << " bài hát từ " << filename << std::endl;
}
void MusicLibrary::addSong(const Song &song)
{
    auto ptr = std::make_unique<Song>(song);
    songIndexByID[song.id] = ptr.get();
    songIndexByTitle[song.title] = ptr.get();
    artistIndex[song.artist].push_back(ptr.get());
    songs.push_back(move(ptr));
}

void MusicLibrary::displayAll() const
{
    std::cout << "\n--- Music Library ---\n";
    for (const auto &s : songs)
    {
        s->display();
    }
}

const std::vector<std::unique_ptr<Song>> &MusicLibrary::getAllSongs() const // trả về toàn bộ dữ liệu trong struct để phục vụ cho hàm add mọi dữ liệu vào queue
{
    return songs;
}

Song *MusicLibrary::findSongByID(int id)
{
    auto it = songIndexByID.find(id); // lấy con trỏ đến bài hát có số ID cần tìm
    if (it != songIndexByID.end())    // chỉ cần khác con con trỏ đến sau phần tử cuối cùng
    {
        std::cout << "Đã tìm thấy ID : " << id << std::endl;
        it->second->display();
        return it->second;
    }
    else
    {
        std::cout << " Không tìm thấy : " << std::endl;
    }
    return nullptr;
}

Song *MusicLibrary::findSongByTitle(std::string title)
{
    auto it = songIndexByTitle.find(title);
    if (it != songIndexByTitle.end())
    {
        std::cout << " Đã tìm thấy title : " << title << std::endl;
        it->second->display();
        return it->second;
    }
    else
    {
        std::cout << " Không tìm thấy : " << std::endl;
    }
    return nullptr;
}

std::vector<const Song *> MusicLibrary::findSongByArtist(std::string artist)
{
    std::vector<const Song *> result;
    auto it = artistIndex.find(artist);
    if (it != artistIndex.end())
    {
        for (Song *a : it->second)
        {
            result.push_back(a);
        }
    }

    return result;
}

void MusicLibrary::displayFindByArtist(const std::string &artist)
{
    auto songbyartist = findSongByArtist(artist);
    if (songbyartist.empty())
    {
        std::cout << " rỗng " << std::endl;
    }
    else
    {
        for (const auto &a : songbyartist)
        {
            a->display();
        }
    }
}