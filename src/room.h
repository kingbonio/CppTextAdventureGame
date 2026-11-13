#pragma once
#include "item.h"
#include "monster.h"
#include "types.h"
#include <string>
#include <vector>
#include <memory>
#include <optional>

class Room;

struct Exit {
    Room* destination = nullptr;
    bool locked = false;
    std::string requiredKey;
};

class Room {
    private:
        std::string name;
        std::string description;
        std::vector<Item> items;
        std::vector<std::unique_ptr<Monster>> monsters;
        Exit north;
        Exit south;

    public:
        Room(const std::string& name, const std::string& description);

        void setNorth(Room* destination, bool locked = false, const std::string& requiredKey = "");
        
        void setSouth(Room* destination, bool locked = false, const std::string& requiredKey = "");

        void addItem(const Item& item);

        void addMonster(std::unique_ptr<Monster> monster);

        void unlockDoor(Direction direction);

        std::optional<Item> takeItem(const std::string& itemName);

        Monster* findMonster(const std::string& monsterId);

        void removeDeadMonsters();

        const Exit& getExit(Direction direction) const;

        std::string getName() const;

        std::string describe() const;
};
