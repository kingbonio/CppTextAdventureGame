#include "item.h"

Item::Item(const std::string& name, int weight, int hitpoints): name(name), weight(weight), hitpoints(hitpoints) {}

std::string Item::getName() const {
    return name;
}

std::string Item::describe() const {
    return name + " (" + std::to_string(weight) + " kg)";
}

int Item::getAttackDamage() const {
    return hitpoints;
}
