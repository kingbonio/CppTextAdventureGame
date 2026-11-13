#include "monster.h"

Monster::Monster(const std::string& name, int health, int attackDamage, const std::string& identifier) : Character(name, health, attackDamage), identifier(identifier)  {}

std::string Monster::getId() const {
    return identifier;
}

std::string Monster::determineCurrentState() const {
    if (!isDead()) {
        return "It has " + std::to_string(health) + " health left";
    } else {
        return "The " + identifier + " has died";
    }
}

Rat::Rat(const std::string& name) : Monster(name, 6, 1, "rat") {}

std::string Rat::describe() const {
    return name + " with red eyes and sharp teeth";
}

Goblin::Goblin(const std::string& name) : Monster(name, 12, 3, "goblin") {}

std::string Goblin::describe() const {
    return name + " brandishing a large club";
}
