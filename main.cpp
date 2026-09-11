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
        Room room1;
        Room room2;
        Player player;

    public:
        Game(Room room1, Room room2, Player player) : room1(room1), room2(room2), player(player) {

        }
};

int main() {

    Item item1{"Rusty Sword", 5};
    Item item2{"Shiny Dagger", 2};

    Room room1{"Dining room", "A large dining room with dusty furniture and a weapons rack"};
    room1.addItem(item1);
    room1.addItem(item2);

    Room room2{"Garderobe", "A small room with a wooden toilet"};

    room1.setNorth(&room2);
    room2.setSouth(&room1);

    Player player{"Gary", room1};


    std::cout << player.look() << "\n";
    
    std::string line;

    std::cout << "\nPlease type your next action and press return\n\n";

    while (true) {
        std::cout << "> " << std::flush;
        if (!std::getline(std::cin, line)) break;

        for (char& c : line) {
            c = std::tolower(static_cast<unsigned char>(c));
        }
        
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
            
            break;
        } else {
            std::cout << "Unrecognised command, choose from 'look', 'north', 'south', 'quit'\n\n";
        }
    }

    return 0;
}