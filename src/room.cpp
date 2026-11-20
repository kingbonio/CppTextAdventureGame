#include "room.h"
#include "utils.h"
#include <string>
#include <vector>
#include <algorithm>
#include <utility>

Room::Room(const std::string& name, const std::string& description) : name(name), description(description) {}

void Room::setNorth(Room* destination, bool locked, const std::string& requiredKey) {
    north.destination = destination;
    north.locked = locked;
    north.requiredKey = requiredKey;
}

void Room::setSouth(Room* destination, bool locked, const std::string& requiredKey) {
    south.destination = destination;
    south.locked = locked;
    south.requiredKey = requiredKey;
}

void Room::addItem(const Item& item) {
    items.push_back(item);
}

void Room::addMonster(std::unique_ptr<Monster> monster) {
    monsters.push_back(std::move(monster));
}

void Room::unlockDoor(Direction direction) {
    Exit& exit = const_cast<Exit&>(getExit(direction));
    exit.locked = false;
    exit.requiredKey = "";
}

std::optional<Item> Room::takeItem(const std::string& itemName) {
    const std::string formattedItemName = toLower(itemName);

    auto it = std::find_if(items.begin(), items.end(),
        [&formattedItemName](const Item& item) { return toLower(item.getName()) == formattedItemName; });

    if (it == items.end()) {
        return std::nullopt;
    }

    Item found = *it;
    items.erase(it);
    return found;
}

Monster* Room::findMonster(const std::string& monsterId) {
    const std::string formattedMonsterId = toLower(monsterId);

    auto it = std::find_if(monsters.begin(), monsters.end(),
        [&formattedMonsterId](const std::unique_ptr<Monster>& monster) { return toLower(monster->getId()) == formattedMonsterId; });

    if (it == monsters.end()) {
        return nullptr;
    }

    return it->get();
}

void Room::removeDeadMonsters() {
    std::erase_if(monsters, [](const std::unique_ptr<Monster>& monster) { return monster->isDead(); });
}

const Exit& Room::getExit(Direction direction) const {
    switch (direction) {
        case Direction::North:
            return north;
        case Direction::South:
            return south;
    }
}

std::string Room::getName() const {
    return name;
}

std::string Room::describe() const {
    std::string response =  name + "\n" + description;
    if (items.empty()) {
        response += "\nThe room contains no items";
    } else {
        for (const Item& item : items) {
            response += "\n" + item.describe();
        }
    }

    if (monsters.empty()) {
        response += "\nThere are no monsters in this room";
    } else {
        response += "\nMonsters in this room:";
        for (const std::unique_ptr<Monster>& monster : monsters) {
            response += "\n" + monster->describe();
        }
    }

    if (north.destination != nullptr || south.destination != nullptr) {
        response += '\n';
        response += "Exits:";
        if (north.destination != nullptr) {
            response += "\nNorth (" + north.destination->getName() + ")";
            if (north.locked) {
                response += " is locked";
            }
        }
        if (south.destination != nullptr) {
            response += "\nSouth (" + south.destination->getName() + ")";
            if (south.locked) {
                response += " is locked";
            }
        }
    } else {
        response += "\nThere are no exits in this room";
    }

    return response;
}
