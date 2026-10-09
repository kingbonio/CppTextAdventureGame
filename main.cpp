#include <iostream>
#include <string>
#include <vector>
#include <cctype>
#include <memory>

enum class Direction { North, South };

enum class MoveResult { Moved, NoExit, Locked };

class Item {
    private:
        std::string name;
        int weight;

    public:
        Item(const std::string& name, int weight): name(name), weight(weight) {}

        std::string describe() const {
            return name + " (" + std::to_string(weight) + " kg)";
        }
};

class Room;
struct Exit {
    Room* destination = nullptr;
    bool locked = false;
};

class Room {
    private:
        std::string name;
        std::string description;
        std::vector<Item> items;
        Exit north;
        Exit south;

    public:
        Room(const std::string& name, const std::string& description) : name(name), description(description) {}

        void setNorth(Room* north, bool locked = false) {
            this->north.destination = north;
            this->north.locked = locked;
        }
        
        void setSouth(Room* south, bool locked = false) {
            this->south.destination = south;
            this->south.locked = locked;
        }

        void addItem(const Item& item) {
            items.push_back(item);
        }

        const Exit& getExit(Direction dir) const {
            switch (dir) {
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

    public:
        Player(const std::string& name, Room& currentRoom) : name(name), currentRoom(&currentRoom) {}

        MoveResult move(Direction dir) {
            Exit exit = currentRoom->getExit(dir);

            if (exit.destination != nullptr && !exit.locked) {
                currentRoom = exit.destination;
                return MoveResult::Moved;
            } else if (exit.destination != nullptr && exit.locked) {
                return MoveResult::Locked;
            } else {
                return MoveResult::NoExit;
            }
        }

        std::string look() const {
            return currentRoom->describe();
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
            if (line == "north") {
                MoveResult result = player->move(Direction::North);
                switch (result) {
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
            } else if (line == "south") {
                MoveResult result = player->move(Direction::South);
                switch (result) {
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
            } else if (line == "look") {
                std::cout << player->look() << "\n\n";
            } else if (line == "quit") {
                std::cout << "Quitting...\n";
                
                return false;
            } else {
                std::cout << "Unrecognised command, choose from 'look', 'north', 'south', 'quit'\n\n";
            }

            return true;
        }

    public:
        explicit Game(const std::string& playerName) {
            Room* diningRoom = addRoom("Dining room", "A large dining room with dusty furniture and a weapons rack");
            Room* garderobe = addRoom("Garderobe", "A small room with a wooden toilet");
            Room* oubliette = addRoom("Oubliette", "A dark, damp dungeon");

            Item item1{"Rusty Sword", 5};
            Item item2{"Shiny Dagger", 2};

            diningRoom->addItem(item1);
            diningRoom->addItem(item2);

            diningRoom->setNorth(garderobe, false);
            garderobe->setSouth(diningRoom, false);
            garderobe->setNorth(oubliette, false);
            oubliette->setSouth(garderobe, true);


            player = std::make_unique<Player>(playerName, *diningRoom);
        }

        void run() {
            std::cout << player->look() << "\n";
            
            std::string line;

            std::cout << "\nPlease type your next action and press return\n\n";

            while (true) {
                std::cout << "> " << std::flush;
                if (!std::getline(std::cin, line)) break;

                for (char& c : line) {
                    c = std::tolower(static_cast<unsigned char>(c));
                }
                
                if (!handleCommand(line)) {
                    break;
                }
            }
        }
};

int main() {

    Game game{"Stephen"};

    game.run();

    return 0;
}