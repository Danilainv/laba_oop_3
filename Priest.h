#pragma once

#include "Unit.h"
#include "CanHeal.h"

class Priest : public Unit, public CanHeal {

    int heal_power = 20;
    int heal_range = 4;

public:
    Priest() : Unit(100, 0, 0, 5, 2, DamageType::Light, 10, 4) {}

    ~Priest() override = default;

    std::unique_ptr<Unit> clone() const override {
        return std::make_unique<Priest>(*this);
    }
    std::string typeName() const override { 
        return "Priest";
    }

    UnitType unitType() const override {
        return UnitType::Light;
    }

    void heal(Unit& ally) override {
        ally.receiveHeal(heal_power);
    }

    int healRange() const override {
        return heal_range;
    }

    int healPower() const override {
        return heal_power;
    }


};