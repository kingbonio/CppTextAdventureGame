#include <iostream>
#include <string>
#include <vector>
#include <cctype>

enum class Direction { North, South };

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

class Room {
    private:
        std::string name;
        std::string description;
        std::vector<Item> items;
        Room* north = nullptr;
        Room* south = nullptr;

    public:
        Room(const std::string& name, const std::string& description) : name(name), description(description) {}
        
        void setNorth(Room* north) {
            this->north = north;
        }
        
        void setSouth(Room* south) {
            this->south = south;
        }

        void addItem(const Item& item) {
            items.push_back(item);
        }

        Room* getExit(Direction dir) const {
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

            if (north != nullptr || south != nullptr) {
                response += '\n';
                response += "Exits: ";
                if (north != nullptr) {
                    response += "\n north (" + north->getName() + ")";
                }
                if (south != nullptr) {
                    response += "\n south (" + south->getName() + ")";
                }
            } else {
                response += "\n There are no exits in this room";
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

        bool move(Direction dir) {
            Room* exit = currentRoom->getExit(dir);

            if (exit != nullptr) {
                currentRoom = exit;
                return true;
            } else {
                return false;
            }
        }

        std::string look() const {
            return currentRoom->describe();
        }
};

class Game {
    private:
        Room diningRoom;
        Room garderobe;
        Player player;

        bool handleCommand(const std::string& line) {
            if (line == "north") {
                bool successful = player.move(Direction::North);
                if (successful) {
                    std::cout << "You have moved north" << "\n\n";
                    std::cout << player.look() << "\n\n";
                } else {
                    std::cout << "There are no exits to the north here" << "\n\n";
                }
            } else if (line == "south") {
                bool successful = player.move(Direction::South);
                if (successful) {
                    std::cout << "You have moved south" << "\n\n";
                    std::cout << player.look() << "\n\n";
                } else {
                    std::cout << "There are no exits to the south here" << "\n\n";
                }
            } else if (line == "look") {
                std::cout << player.look() << "\n\n";
            } else if (line == "quit") {
                std::cout << "Quitting...\n";
                
                return false;
            } else {
                std::cout << "Unrecognised command, choose from 'look', 'north', 'south', 'quit'\n\n";
            }

            return true;
        }

    public:
        explicit Game(const std::string& playerName) : 
            diningRoom{"Dining room", "A large dining room with dusty furniture and a weapons rack"},
            garderobe{"Garderobe", "A small room with a wooden toilet"},
            player{playerName, diningRoom} {

            Item item1{"Rusty Sword", 5};
            Item item2{"Shiny Dagger", 2};

            diningRoom.addItem(item1);
            diningRoom.addItem(item2);

            diningRoom.setNorth(&garderobe);
            garderobe.setSouth(&diningRoom);
        }

        void run() {
            std::cout << player.look() << "\n";
            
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