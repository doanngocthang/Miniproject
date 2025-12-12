#include <iostream>
#include "MusicPlayer.h"
#include "MusicLibarary.h" // Đảm bảo include đúng tên tệp (có thể là MusicLibrary.h)
#include "PlaybackQueue.h"
#include "PlaybackHistory.h"
#include "song.h"

int main()
{
    MusicPlayer player;

    std::cout << "===== BẮT ĐẦU KIỂM TRA MUSIC PLAYER =====\n"
              << std::endl;

    // ----------------------------------------------------------------
    // TEST 1: TẢI THƯ VIỆN
    // ----------------------------------------------------------------
    std::cout << "--- TEST 1: Tải thư viện (loadLibrary) ---" << std::endl;

    std::string filePath = "C:/Users/Hi/Documents/FresherEMB/Assigment/DN25.FR.EMB.01.ThangDN14.MiniProject/songs.txt";

    player.loadLibrary(filePath);
    std::cout << "\n";

    // ----------------------------------------------------------------
    // TEST 2: TÌM KIẾM (findSongsByArtist)
    // ----------------------------------------------------------------
    std::cout << "--- TEST 2: Tìm kiếm nghệ sĩ (findSongsByArtist) ---" << std::endl;
    std::cout << "Tìm 'Queen':\n";
    player.findSongsByArtist("Queen");

    std::cout << "\nTìm 'The Beatles':\n";
    player.findSongsByArtist("The Beatles");

    std::cout << "\nTìm 'Nghệ sĩ không tồn tại':\n";
    player.findSongsByArtist("Nghệ sĩ không tồn tại");
    std::cout << "\n";

    // ----------------------------------------------------------------
    // TEST 3: THÊM ALBUM VÀO HÀNG ĐỢI (addAlbumToQueue)
    // ----------------------------------------------------------------
    std::cout << "--- TEST 3: Thêm Album vào hàng đợi (addAlbumToQueue) ---" << std::endl;
    std::cout << "Thêm album 'The Wall':\n";
    player.addAlbumToQueue("The Wall"); // Giả sử ID 401, 403

    std::cout << "\nThêm album 'Led Zeppelin IV':\n";
    player.addAlbumToQueue("Led Zeppelin IV"); // Giả sử ID 201, 202

    std::cout << "\n--- Hàng đợi hiện tại (sau khi thêm 2 album) ---";
    player.displayQueue();
    std::cout << "\n";

    // ----------------------------------------------------------------
    // TEST 4: CHỌN VÀ PHÁT BÀI HÁT (selectAndPlaySong)
    // ----------------------------------------------------------------
    std::cout << "--- TEST 4: Chọn và phát (selectAndPlaySong) ---" << std::endl;
    std::cout << "Chọn bài 501 (Hotel California):\n";
    player.selectAndPlaySong(501); // Thêm 501 vào cuối queue
    player.getCurrentSong();

    std::cout
        << "\nChọn bài 301 (Hey Jude):\n";
    player.selectAndPlaySong(301); // Thêm 301 vào cuối queue, đẩy 501 vào history
    player.getCurrentSong();

    std::cout << "\nChọn bài 999 (ID không tồn tại):\n";
    player.selectAndPlaySong(999); // Test lỗi
    player.getCurrentSong();

    std::cout
        << "\n--- Hàng đợi hiện tại (sau khi thêm 501, 301) ---";
    player.displayQueue(); // Sẽ là [401, 403, 201, 202, 501, 301]
    std::cout << "\n";

    // ----------------------------------------------------------------
    // TEST 5: CHUYỂN BÀI TRONG HÀNG ĐỢI (playNextInQueue)
    // ----------------------------------------------------------------
    std::cout << "--- TEST 5: Chuyển bài kế tiếp (playNextInQueue) ---" << std::endl;

    std::cout << "\nGọi playNextInQueue():\n";
    player.playNextInQueue();
    player.getCurrentSong();

    std::cout << "\nGọi playNextInQueue():\n";
    player.playNextInQueue();
    player.getCurrentSong();

    std::cout << "\nGọi playNextInQueue():\n";
    player.playNextInQueue();
    player.getCurrentSong();
    std::cout << "\n";

    // ----------------------------------------------------------------
    // TEST 6: PHÁT BÀI TRƯỚC ĐÓ (playPreviousFromHistory)
    // ----------------------------------------------------------------
    std::cout << "--- TEST 6: Quay lại bài trước (playPreviousFromHistory) ---" << std::endl;
    std::cout << "Lịch sử (History) hiện tại (từ dưới lên): [501, 301, 401, 403]";

    std::cout << "\nGọi playPreviousFromHistory():\n";
    player.playPreviousFromHistory();
    player.getCurrentSong();

    std::cout << "\nGọi playPreviousFromHistory():\n";
    player.playPreviousFromHistory();
    player.getCurrentSong();

    std::cout << "\nGọi playPreviousFromHistory():\n";
    player.playPreviousFromHistory();
    player.getCurrentSong();

    std::cout << "\nGọi playPreviousFromHistory():\n";
    player.playPreviousFromHistory();
    player.getCurrentSong();

    std::cout << "\nGọi playPreviousFromHistory() (Lịch sử rỗng):\n";
    player.playPreviousFromHistory();
    player.getCurrentSong();
    std::cout << "\n";

    // ----------------------------------------------------------------
    // TEST 7: XÓA BÀI HÁT KHỎI HÀNG ĐỢI (removeSongFromQueue)
    // ----------------------------------------------------------------
    std::cout << "--- TEST 7: Xóa bài hát khỏi hàng đợi (removeSongFromQueue) ---" << std::endl;
    std::cout << "--- Hàng đợi TRƯỚC KHI XÓA ---";
    player.displayQueue(); // [401, 403, 201, 202, 501, 301]

    std::cout << "\nXóa bài 201 (Led Zeppelin):\n";
    player.removeSongFromQueue(201);

    std::cout << "\nXóa bài 301 (Hey Jude):\n";
    player.removeSongFromQueue(301);

    std::cout << "\n--- Hàng đợi SAU KHI XÓA ---";
    player.displayQueue();
    std::cout << "\n";

    // ----------------------------------------------------------------
    // TEST 8: CHẾ ĐỘ PHÁT NGẪU NHIÊN (Shuffle)
    // ----------------------------------------------------------------
    std::cout << "--- TEST 8: Chế độ phát ngẫu nhiên (Shuffle) ---" << std::endl;
    std::cout << "Tạo danh sách shuffle (dựa trên queue hiện tại [401, 403, 202, 501]):\n";
    player.shuffleQueue();

    std::cout << "\nGọi playNextShuffled():\n";
    player.playNextShuffled(); // Phát bài ngẫu nhiên đầu tiên
    player.getCurrentSong();   // Bài hát hiện tại sẽ là bài shuffle #1

    std::cout << "\nGọi playNextShuffled():\n";
    player.playNextShuffled(); // Phát bài ngẫu nhiên thứ hai
    player.getCurrentSong();   // Bài hát hiện tại sẽ là bài shuffle #2

    std::cout << "\nKiểm tra history sau khi shuffle:";
    player.playPreviousFromHistory(); // Lấy lại bài shuffle #2
    player.getCurrentSong();          // Phải là bài shuffle #2
    std::cout << "\n";

    // ----------------------------------------------------------------
    // TEST 9: TẠO PLAYLIST THÔNG MINH (createSmartPlaylist)
    // ----------------------------------------------------------------
    std::cout << "--- TEST 9: Tạo Playlist Thông minh (createSmartPlaylist) ---" << std::endl;
    std::cout << "Tạo playlist từ ID 401 (Comfortably Numb - Album: The Wall):\n";
    player.createSmartPlaylist(401);
    std::cout << "\n===== KIỂM TRA HOÀN TẤT =====\n";
    return 0;
}