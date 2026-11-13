#pragma once
#include "character.h"
#include <string>

class Monster : public Character {
    private:
        std::string identifier;

    public:
        Monster(const std::string& name, int health, int attackDamage, const std::string& identifier);

        virtual std::string describe() const = 0;

        std::string getId() const;

        std::string determineCurrentState() const override;
};

class Rat : public Monster {
    public:
        explicit Rat(const std::string& name);

        std::string describe() const override;
};

class Goblin : public Monster {
    public:
        explicit Goblin(const std::string& name);

        std::string describe() const override;
};
