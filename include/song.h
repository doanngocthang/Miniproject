#pragma once
#include <iostream>
#include <string>

struct Song
{
    int id;
    std::string title;
    std::string artist;
    std::string album;
    double duration;
    void display() const;
};