#include <iostream>
#include <string>
#include <vector>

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

    public:
        Room(const std::string& name, const std::string& description) : name(name), description(description) {}
        
        void addItem(const Item& item) {
            items.push_back(item);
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

            return response;
        }
};

int main() {

    Item item1{"Rusty Sword", 5};
    Item item2{"Shiny Dagger", 2};

    Room room1{"Dining room", "A large dining room with dusty furniture and a weapons rack"};
    room1.addItem(item1);
    room1.addItem(item2);

    Room room2{"Garderobe", "A small room with a wooden toilet"};

    std::cout << room1.describe() << "\n";
    std::cout << room2.describe() << "\n";

    return 0;
}