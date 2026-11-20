#include "utils.h"
#include "types.h"
#include <cctype>

std::string toLower(std::string s) {
    for (char& c : s) {
        c = std::tolower(static_cast<unsigned char>(c));
    }
    return s;
}

std::string directionToString(Direction direction) {
    switch (direction) {
        case Direction::North:
            return "north";
        case Direction::South:
            return "south";
    }
}