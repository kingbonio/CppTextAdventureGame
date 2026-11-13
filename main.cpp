#include <iostream>
#include <string>
#include <vector>
#include <cctype>
#include <memory>
#include <optional>
#include <algorithm>
#include <utility>

enum class Direction { North, South };

enum class MoveResult { Moved, NoExit, Locked, Unlocked };

std::string toLower(std::string s) {
    for (char& c : s) {
        c = std::tolower(static_cast<unsigned char>(c));
    }
    return s;
}

class Character {
    protected:
        std::string name;
        int health;
        int attackDamage;

    public:
        Character(const std::string& name, int health, int attackDamage) : name(name), health(health), attackDamage(attackDamage) {}

        virtual ~Character() = default;

        virtual int getAttackDamage() const {
            return attackDamage;
        }

        std::string damage(int amount) {
            health -= amount;

            return determineCurrentState();
        }

        virtual std::string determineCurrentState() const = 0;

        bool isDead() const {
            return health < 1;
        }
};

class Monster : public Character {
    private:
        std::string identifier;

    public:
        Monster(const std::string& name, int health, int attackDamage, const std::string& identifier) : Character(name, health, attackDamage), identifier(identifier)  {}

        virtual std::string describe() const = 0;

        std::string getId() const {
            return identifier;
        }

        std::string determineCurrentState() const override {
            if (!isDead()) {
                return "It has " + std::to_string(health) + " health left";
            } else {
                return "The " + identifier + " has died";
            }
        }
};

class Rat : public Monster {
    public:
        explicit Rat(const std::string& name) : Monster(name, 6, 1, "rat") {}

        std::string describe() const override {
            return name + " with red eyes and sharp teeth";
        }
};

class Goblin : public Monster {
    public:
        explicit Goblin(const std::string& name) : Monster(name, 12, 3, "goblin") {}

        std::string describe() const override {
            return name + " brandishing a large club";
        }
};

class Item {
    private:
        std::string name;
        int weight;
        int hitpoints;

    public:
        Item(const std::string& name, int weight, int hitpoints): name(name), weight(weight), hitpoints(hitpoints) {}

        std::string getName() const {
            return name;
        }

        std::string describe() const {
            return name + " (" + std::to_string(weight) + " kg)";
        }

        int getAttackDamage() const {
            return hitpoints;
        }
};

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
        Room(const std::string& name, const std::string& description) : name(name), description(description) {}

        void setNorth(Room* destination, bool locked = false, const std::string& requiredKey = "") {
            north.destination = destination;
            north.locked = locked;
            north.requiredKey = requiredKey;
        }
        
        void setSouth(Room* destination, bool locked = false, const std::string& requiredKey = "") {
            south.destination = destination;
            south.locked = locked;
            south.requiredKey = requiredKey;
        }

        void addItem(const Item& item) {
            items.push_back(item);
        }

        void addMonster(std::unique_ptr<Monster> monster) {
            monsters.push_back(std::move(monster));
        }

        void unlockDoor(Direction direction) {
            Exit& exit = const_cast<Exit&>(getExit(direction));
            exit.locked = false;
            exit.requiredKey = "";
        }

        std::optional<Item> takeItem(const std::string& itemName) {
            auto it = std::find_if(items.begin(), items.end(),
                [&itemName](const Item& item) { return toLower(item.getName()) == itemName; });

            if (it == items.end()) {
                return std::nullopt;
            }

            Item found = *it;
            items.erase(it);
            return found;
        }

        Monster* findMonster(const std::string& monsterId) {
            auto it = std::find_if(monsters.begin(), monsters.end(),
                [&monsterId](const std::unique_ptr<Monster>& monster) { return toLower(monster->getId()) == monsterId; });

            if (it == monsters.end()) {
                return nullptr;
            }

            return it->get();
        }

        void removeDeadMonsters() {
            std::erase_if(monsters, [](const std::unique_ptr<Monster>& monster) { return monster->isDead(); });
        }

        const Exit& getExit(Direction direction) const {
            switch (direction) {
                case Direction::North:
                    return north;
                case Direction::South:
                    return south;
            }
        }

        std::string getName() const {
            return name;
        }

        std::string describe() const {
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
};

class Player {
    private:
        std::string name;
        Room* currentRoom;
        std::vector<Item> inventory;
        int health;
        int baseDamage;

    public:
        Player(const std::string& name, Room& currentRoom, int health, int baseDamage) : name(name), currentRoom(&currentRoom), health(health), baseDamage(baseDamage) {}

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
            for (const Item& invetoryItem : inventory) {
                if (toLower(invetoryItem.getName()) == toLower(item)) {
                    return true;
                }
            }
            return false;
        }

        std::string listInventory() const {
            if (inventory.size() == 0) {
                return "Your inventory is empty";
            }

            std::string inventoryList = "Inventory";
            for (const Item& item : inventory) {
                inventoryList += "\n" + item.getName();
            }

            return inventoryList;
        }

        int getAttackDamage() const {
            if (inventory.size() == 0) {
                return baseDamage;
            }

            auto it = std::max_element(inventory.begin(), inventory.end(), [](Item const& lhs, Item const& rhs) {
                return lhs.getAttackDamage() < rhs.getAttackDamage();
            });

            if (it->getAttackDamage() > baseDamage) {
                return it->getAttackDamage();
            } else {
                return baseDamage;
            }
        }

        std::string damage(int amount) {
            health -= amount;

            return determineCurrentState();
        }

        std::string determineCurrentState() const {
            if (!isDead()) {
                return "You have " + std::to_string(health) + " health left";
            } else {
                return "You have died.";
            }
        }

        bool isDead() const {
            return health < 1;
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