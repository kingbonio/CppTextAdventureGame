#pragma once
#include <string>

class Character {
    protected:
        std::string name;
        int health;
        int attackDamage;

    public:
        Character(const std::string& name, int health, int attackDamage);

        virtual ~Character() = default;

        virtual int getAttackDamage() const;

        std::string damage(int amount);

        virtual std::string determineCurrentState() const = 0;

        bool isDead() const;
};
