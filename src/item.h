#pragma once
#include <string>

class Item {
    private:
        std::string name;
        int weight;
        int hitpoints;

    public:
        Item(const std::string& name, int weight, int hitpoints);

        std::string getName() const;
        std::string describe() const;
        int getAttackDamage() const;
};