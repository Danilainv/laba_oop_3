#pragma once

#include "GameField.h"
#include "Base.h"
#include <iostream>

class BuildMediator {

private:
    GameField& field_;
    Base& base_;

public:

    BuildMediator(GameField& field, Base& base)
        : field_(field), base_(base) {}

    bool build(const std::string& type, int x, int y) {

        if (!field_.inBounds(x, y)) {
            std::cerr << "Build failed: coordinates out of bounds.\n";
            return false;
        }
        if (!field_.isCellFree(x, y)) {
            std::cerr << "Build failed: cell is occupied.\n";
            return false;
        }

        auto building = base_.build(type, x, y);
        if (!building) {
            std::cerr << "Build failed: unknown type or not enough resources.\n";
            return false;
        }


        if (!field_.addBuilding(std::move(building))) {
            std::cerr << "Build failed: could not place building on field.\n";
            return false;
        }

        return true;
    }
};