#include "character.h"
#include <string>

Character::Character(const std::string& name, int health, int attackDamage) : name(name), health(health), attackDamage(attackDamage) {}

int Character::getAttackDamage() const {
    return attackDamage;
}

std::string Character::damage(int amount) {
    health -= amount;

    return determineCurrentState();
}

bool Character::isDead() const {
    return health < 1;
}
