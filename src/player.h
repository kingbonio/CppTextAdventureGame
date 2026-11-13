#pragma once
#include "character.h"
#include "types.h"
#include "item.h"
#include "utils.h"
#include <vector>
#include <string>

class Room;

class Player : public Character {
    private:
        Room* currentRoom;
        std::vector<Item> inventory;

    public:
        Player(const std::string& name, Room& currentRoom, int health, int attackDamage);

        MoveResult move(Direction dir);

        std::string look() const;

        Room* getCurrentRoom();

        void addItem(const Item& item);

        bool hasItem(const std::string& item) const;

        std::string listInventory() const;

        int getAttackDamage() const override;

        std::string determineCurrentState() const override;
};
