#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <optional>
#include <algorithm>
#include <utility>
#include "types.h"
#include "utils.h"
#include "item.h"
#include "character.h"
#include "monster.h"
#include "room.h"

class Player : public Character {
    private:
        Room* currentRoom;
        std::vector<Item> inventory;

    public:
        Player(const std::string& name, Room& currentRoom, int health, int attackDamage) : Character(name, health, attackDamage), currentRoom(&currentRoom) {}

        MoveResult move(Direction dir) {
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

        std::string look() const {
            return currentRoom->describe();
        }

        Room* getCurrentRoom() {
            return currentRoom;
        }

        void addItem(const Item& item) {
            inventory.push_back(item);
        }

        bool hasItem(const std::string& item) const {
            for (const Item& inventoryItem : inventory) {
                if (toLower(inventoryItem.getName()) == toLower(item)) {
                    return true;
                }
            }
            return false;
        }

        std::string listInventory() const {
            if (inventory.empty()) {
                return "Your inventory is empty";
            }

            std::string inventoryList = "Inventory";
            for (const Item& item : inventory) {
                inventoryList += "\n" + item.getName();
            }

            return inventoryList;
        }

        int getAttackDamage() const override {
            if (inventory.empty()) {
                return attackDamage;
            }

            auto it = std::max_element(inventory.begin(), inventory.end(), [](Item const& lhs, Item const& rhs) {
                return lhs.getAttackDamage() < rhs.getAttackDamage();
            });

            return std::max(it->getAttackDamage(), attackDamage);
        }

        std::string determineCurrentState() const override {
            if (!isDead()) {
                return "You have " + std::to_string(health) + " health left";
            } else {
                return "You have died.";
            }
        }
};

class Game {
    private:
        std::vector<std::unique_ptr<Room>> rooms;
        std::unique_ptr<Player> player;
        
        Room* addRoom(const std::string& name, const std::string& description) {
            rooms.push_back(std::make_unique<Room>(name, description));

            return rooms.back().get();
        }

        bool handleCommand(const std::string& line) {
            auto lineBreak = line.find(' ');

            std::string command = line.substr(0, lineBreak);
            std::string argument;
            if (lineBreak != std::string::npos) {
                argument = line.substr(lineBreak + 1);
            }
            if (command == "north") {
                MoveResult result = player->move(Direction::North);
                switch (result) {
                    case MoveResult::Unlocked:
                        std::cout << "You have unlocked the door and moved north" << "\n\n";
                        std::cout << player->look() << "\n\n";
                        break;
                    case MoveResult::Locked:
                        std::cout << "The exit to the north is locked" << "\n\n";
                        break;
                    case MoveResult::NoExit:
                        std::cout << "There are no exits to the north here" << "\n\n";
                        break;
                    case MoveResult::Moved:
                        std::cout << "You have moved north" << "\n\n";
                        std::cout << player->look() << "\n\n";
                        break;
                }
            } else if (command == "south") {
                MoveResult result = player->move(Direction::South);
                switch (result) {
                    case MoveResult::Unlocked:
                        std::cout << "You have unlocked the door and moved south" << "\n\n";
                        std::cout << player->look() << "\n\n";
                        break;
                    case MoveResult::Locked:
                        std::cout << "The exit to the south is locked" << "\n\n";
                        break;
                    case MoveResult::NoExit:
                        std::cout << "There are no exits to the south here" << "\n\n";
                        break;
                    case MoveResult::Moved:
                        std::cout << "You have moved south" << "\n\n";
                        std::cout << player->look() << "\n\n";
                        break;
                }
            } else if (command == "look") {
                std::cout << player->look() << "\n\n";
            } else if (command == "inventory") {
                std::string inventory = player->listInventory();
                if (inventory.empty()) {
                    std::cout << "There are no items in your inventory\n\n";
                } else {
                    std::cout << player->listInventory() << "\n\n";
                }
            } else if (command == "take") {
                if (argument.empty()) {
                    std::cout << "Please provide an item name to take\n\n";
                } else {
                    std::optional<Item> itemOpt = player->getCurrentRoom()->takeItem(argument);
                    if (itemOpt.has_value()) {
                        player->addItem(*itemOpt);
                        std::cout << "You have picked up the " << itemOpt->getName() << "\n\n";
                    } else {
                        std::cout << "There is no item here called '" << argument << "'\n\n";
                    }
                }
            } else if (command == "attack") {
                if (argument.empty()) {
                    std::cout << "Which monster would you like to attack?\n\n";
                } else {
                    Monster* monster = player->getCurrentRoom()->findMonster(argument);
                    if (monster != nullptr) {

                        std::cout << "You attacked " << monster->getId() << "\n\n";
                        std::cout << monster->damage(player->getAttackDamage()) + "\n\n";

                        if (!monster->isDead()) {
                            std::cout << "The " + monster->getId() + " has attacked you\n\n";
                            std::cout << player->damage(monster->getAttackDamage()) + "\n\n";

                            if (player->isDead()) {
                                std::cout << "Game Over\n";
                                std::cout << "Please restart to try again\n";
                                return false;
                            }
                        } else {
                            player->getCurrentRoom()->removeDeadMonsters();
                        }
                    } else {
                        std::cout << "There is no monster here called " << argument << "\n\n";
                    }
                }
            } else if (command == "quit") {
                std::cout << "Quitting...\n";
                
                return false;
            } else {
                std::cout << "Unrecognised command, choose from 'look', 'take (item name)', 'inventory', 'north', 'south', 'attack (monster name)', 'quit'\n\n";
            }

            return true;
        }

    public:
        explicit Game(const std::string& playerName, int playerHealth, int playerBaseDamage) {
            Room* diningRoom = addRoom("Dining room", "A large dining room with dusty furniture and a weapons rack");
            Room* garderobe = addRoom("Garderobe", "A small room with a wooden toilet");
            Room* oubliette = addRoom("Oubliette", "A dark, damp dungeon");

            Item rustySword{"Rusty Sword", 5, 4};
            Item shinyDagger{"Shiny Dagger", 2, 3};
            Item rustyKey{"Rusty key", 1, 0};

            diningRoom->addItem(rustySword);
            diningRoom->addItem(shinyDagger);
            oubliette->addItem(rustyKey);

            diningRoom->setNorth(garderobe, false);
            garderobe->setSouth(diningRoom, false);
            garderobe->setNorth(oubliette, false);
            oubliette->setSouth(garderobe, true, "Rusty key");

            garderobe->addMonster(std::make_unique<Rat>("A large rat"));
            garderobe->addMonster(std::make_unique<Rat>("A large rat"));
            oubliette->addMonster(std::make_unique<Goblin>("A fierce goblin"));


            player = std::make_unique<Player>(playerName, *diningRoom, playerHealth, playerBaseDamage);
        }

        void run() {
            std::cout << player->look() << "\n";
            
            std::string line;

            std::cout << "\nPlease type your next action and press return\n\n";

            while (true) {
                std::cout << "> " << std::flush;
                if (!std::getline(std::cin, line)) break;

                line = toLower(line);
                
                if (!handleCommand(line)) {
                    break;
                }
            }
        }
};

int main() {

    Game game{"Stephen", 14, 2};

    game.run();

    return 0;
}