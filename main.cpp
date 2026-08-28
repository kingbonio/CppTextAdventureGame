#include <iostream>
#include <string>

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

int main() {

    Item item1{"Rusty Sword", 5};
    Item item2{"Shiny Dagger", 2};

    std::cout << item1.describe() << "\n";
    std::cout << item2.describe() << "\n";

    return 0;
}