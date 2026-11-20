#pragma once
#include "room.h"
#include "types.h"
#include "player.h"
#include <string>
#include <vector>
#include <memory>

class Game {
    private:
        std::vector<std::unique_ptr<Room>> rooms;
        std::unique_ptr<Player> player;

        Room* buildWorld();
        
        Room* addRoom(const std::string& name, const std::string& description);

        bool handleCommand(const std::string& line);

        bool handleAttack(const std::string& target);

        void handleMovement(Direction direction);

        void handleTake(const std::string& itemToTake);
    public:
        explicit Game(const std::string& playerName, int playerHealth, int playerBaseDamage);

        void run();
};
