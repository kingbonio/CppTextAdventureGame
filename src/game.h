#pragma once
#include "room.h"
#include "player.h"
#include <string>
#include <vector>
#include <memory>

class Game {
    private:
        std::vector<std::unique_ptr<Room>> rooms;
        std::unique_ptr<Player> player;
        
        Room* addRoom(const std::string& name, const std::string& description);

        bool handleCommand(const std::string& line);

    public:
        explicit Game(const std::string& playerName, int playerHealth, int playerBaseDamage);

        void run();
};
