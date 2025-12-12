cmake_minimum_required(VERSION 3.11)

project(MySongPlayer VERSION 1.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

include_directories(include)

add_library(my_lib STATIC src/MusicLibarary.cpp src/MusicPlayer.cpp src/PlaybackHistory.cpp src/PlaybackQueue.cpp src/PlayNextHistory.cpp src/ShuffleManager.cpp src/song.cpp)

add_executable(main src/main.cpp)

target_link_libraries(main my_lib)
