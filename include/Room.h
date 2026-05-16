#pragma once

#include <string>

class Room {
public:
    int id{0};
    std::string type;
    double price{0.0};
    std::string description;
};
