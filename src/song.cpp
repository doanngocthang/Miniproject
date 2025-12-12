#include "song.h"

void Song::display() const
{
    std::cout << "[" << id << "] " << title << " - " << artist
              << " (" << album << ", " << duration << " mins)" << std::endl;
}