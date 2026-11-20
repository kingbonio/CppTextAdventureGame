#include "game.h"
#include "monster.h"
#include "types.h"
#include "item.h"
#include "utils.h"
#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <optional>


Room* Game::buildWorld() {
    Room* diningRoom = addRoom("Dining room", "A large dining room with dusty furniture and a weapons rack");
    Room* garderobe = addRoom("Garderobe", "A small room with a wooden toilet");
    Room* oubliette = addRoom("Oubliette", "A dark, damp dungeon");

    Item rustySword{"Rusty Sword", 5, 4};
    Item shinyDagger{"Shiny Dagger", 2, 3};
    Item rustyKey{"Rusty key", 1, 0};

    diningRoom->addItem(rustySword);
    diningRoom->addItem(shinyDagger);
    oubliette->addItem(rustyKey);

    diningRoom->setNorth(garderobe);
    garderobe->setSouth(diningRoom);
    garderobe->setNorth(oubliette);
    oubliette->setSouth(garderobe, true, "Rusty key");

    garderobe->addMonster(std::make_unique<Rat>("A large rat"));
    garderobe->addMonster(std::make_unique<Rat>("A large rat"));
    oubliette->addMonster(std::make_unique<Goblin>("A fierce goblin"));

    return diningRoom;
}

Room* Game::addRoom(const std::string& name, const std::string& description) {
    rooms.push_back(std::make_unique<Room>(name, description));

    return rooms.back().get();
}

bool Game::handleCommand(const std::string& line) {
    auto lineBreak = line.find(' ');

    std::string command = line.substr(0, lineBreak);
    std::string argument;
    if (lineBreak != std::string::npos) {
        argument = line.substr(lineBreak + 1);
    }
    if (command == "north") {
        handleMovement(Direction::North);
    } else if (command == "south") {
        handleMovement(Direction::South);
    } else if (command == "look") {
        std::cout << player->look() << "\n\n";
    } else if (command == "inventory") {
        std::cout << player->listInventory() << "\n\n";
    } else if (command == "take") {
        handleTake(argument);
    } else if (command == "attack") {
        return handleAttack(argument);
    } else if (command == "quit") {
        std::cout << "Quitting...\n";
        
        return false;
    } else {
        std::cout << "Unrecognised command, choose from 'look', 'take (item name)', 'inventory', 'north', 'south', 'attack (monster name)', 'quit'\n\n";
    }

    return true;
}

void Game::handleMovement(Direction direction) {
    MoveResult result = player->move(direction);
    switch (result) {
        case MoveResult::Unlocked:
            std::cout << "You have unlocked the door and moved " << directionToString(direction) << "\n\n";
            std::cout << player->look() << "\n\n";
            break;
        case MoveResult::Locked:
            std::cout << "The exit to the " << directionToString(direction) << " is locked" << "\n\n";
            break;
        case MoveResult::NoExit:
            std::cout << "There are no exits to the " << directionToString(direction) << " here" << "\n\n";
            break;
        case MoveResult::Moved:
            std::cout << "You have moved " << directionToString(direction) << "\n\n";
            std::cout << player->look() << "\n\n";
            break;
    }
}

void Game::handleTake(const std::string& itemToTake) {
    if (itemToTake.empty()) {
        std::cout << "Please provide an item name to take\n\n";
        return;
    }

    std::optional<Item> itemOpt = player->getCurrentRoom()->takeItem(itemToTake);
    if (!itemOpt.has_value()) {
        std::cout << "There is no item here called '" << itemToTake << "'\n\n";
        return;
    }

    player->addItem(*itemOpt);
    std::cout << "You have picked up the " << itemOpt->getName() << "\n\n";
}

bool Game::handleAttack(const std::string& target) {
    if (target.empty()) {
        std::cout << "Which monster would you like to attack?\n\n";
        return true;
    }

    Monster* monster = player->getCurrentRoom()->findMonster(target);
    if (monster == nullptr) {
        std::cout << "There is no monster here called " << target << "\n\n";
        return true;
    }
        
    std::cout << "You attacked " << monster->getId() << "\n\n";
    std::cout << monster->damage(player->getAttackDamage()) << "\n\n";
    
    if (monster->isDead()) {
        player->getCurrentRoom()->removeDeadMonsters();
        return true;
    }

    std::cout << "The " << monster->getId() << " has attacked you\n\n";
    std::cout << player->damage(monster->getAttackDamage()) << "\n\n";
        
    if (player->isDead()) {
        std::cout << "Game Over\n";
        std::cout << "Please restart to try again\n";
        return false;
    }
    return true;
}

Game::Game(const std::string& playerName, int playerHealth, int playerBaseDamage) {
    Room* startingRoom = buildWorld();

    player = std::make_unique<Player>(playerName, *startingRoom, playerHealth, playerBaseDamage);
}

void Game::run() {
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