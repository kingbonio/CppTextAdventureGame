#include "player.h"
#include "room.h"
#include "utils.h"
#include <algorithm>

Player::Player(const std::string& name, Room& currentRoom, int health, int attackDamage) : Character(name, health, attackDamage), currentRoom(&currentRoom) {}

MoveResult Player::move(Direction dir) {
    const Exit& exit = currentRoom->getExit(dir);

    if (exit.destination != nullptr && !exit.locked) {
        currentRoom = exit.destination;
        return MoveResult::Moved;
    } else if (exit.destination != nullptr && exit.locked) {
        if (!exit.requiredKey.empty() && hasItem(exit.requiredKey)) {
            currentRoom->unlockDoor(dir);
            currentRoom = exit.destination;
            return MoveResult::Unlocked;
        } else {
            return MoveResult::Locked;
        }
    } else {
        return MoveResult::NoExit;
    }
}

std::string Player::look() const {
    return currentRoom->describe();
}

Room* Player::getCurrentRoom() {
    return currentRoom;
}

void Player::addItem(const Item& item) {
    inventory.push_back(item);
}

bool Player::hasItem(const std::string& item) const {
    for (const Item& inventoryItem : inventory) {
        if (toLower(inventoryItem.getName()) == toLower(item)) {
            return true;
        }
    }
    return false;
}

std::string Player::listInventory() const {
    if (inventory.empty()) {
        return "Your inventory is empty";
    }

    std::string inventoryList = "Inventory";
    for (const Item& item : inventory) {
        inventoryList += "\n" + item.getName();
    }

    return inventoryList;
}

int Player::getAttackDamage() const {
    if (inventory.empty()) {
        return attackDamage;
    }

    auto it = std::max_element(inventory.begin(), inventory.end(), [](Item const& lhs, Item const& rhs) {
        return lhs.getAttackDamage() < rhs.getAttackDamage();
    });

    return std::max(it->getAttackDamage(), attackDamage);
}

std::string Player::determineCurrentState() const {
    if (!isDead()) {
        return "You have " + std::to_string(health) + " health left";
    } else {
        return "You have died.";
    }
}
