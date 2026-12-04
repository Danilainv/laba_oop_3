#pragma once

#include "GameField.h"
#include "Base.h"
#include <iostream>
#include <sstream>

#include "ResearchBarrack.h"

#include "KnightCreator.h"
#include "LightArcherCreator.h"
#include "ValkyrieCreator.h"
#include "PriestCreator.h"
#include "WarlockCreator.h"
#include "FireMageCreator.h"
#include "SpearmanCreator.h"
#include "HeavyArcherCreator.h"

#include "GoldChest.h"
#include "Trap.h"
#include "AltarOfPower.h"
#include "EnergySource.h"

#include "Barrack.h"
#include "Wall.h"

class CreateUnitMediator {

private:

    GameField& field_;
    Base& base_;

    std::unique_ptr<UnitCreator> makeCreator(const std::string& type) const {
        if (type == "Knight")      return std::make_unique<KnightCreator>();
        if (type == "LightArcher") return std::make_unique<LightArcherCreator>();
        if (type == "Valkyrie")    return std::make_unique<ValkyrieCreator>();
        if (type == "Priest")      return std::make_unique<PriestCreator>();
        if (type == "Warlock")     return std::make_unique<WarlockCreator>();
        if (type == "FireMage")    return std::make_unique<FireMageCreator>();
        if (type == "Spearman")    return std::make_unique<SpearmanCreator>();
        if (type == "HeavyArcher") return std::make_unique<HeavyArcherCreator>();
        return nullptr;
    }

public:

    CreateUnitMediator(GameField& field, Base& base)
        : field_(field), base_(base) {
    }

    bool createUnit(const std::string& type, int x, int y) {

        auto creator = makeCreator(type);
        if (!creator) {
            std::cerr << "Create failed: unknown type.\n";
            return false;
        }

        bool check = field_.checkAddUnit(x, y);
        if (!check) { 
            std::cerr << "Create failed: cell is occupeided or out of bounds.\n";
            return false; 
        }

        auto unit = base_.createUnit(*creator, x, y);
        if (!unit) { 
            std::cerr << "Create failed: base is destroyed or out of unit limit.\n";
            return false; }

        field_.addUnitOnField(std::move(unit), x, y);

        return true;

    }
};


class BuildMediator {

private:
    GameField& field_;
    Base& base_;

public:

    BuildMediator(GameField& field, Base& base)
        : field_(field), base_(base) {
    }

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
            std::cerr << "Build failed: unknown type or not enough resources or research.\n";
            return false;
        }


        if (!field_.addBuilding(std::move(building))) {
            std::cerr << "Build failed: could not place building on field.\n";
            return false;
        }

        return true;
    }
};

class ResearchMediator {

private:

    Base& base_;
    std::vector <std::unique_ptr<Research>> research_for_research;

public:

    ResearchMediator(Base& base) : base_(base) {
        research_for_research.push_back(std::make_unique<ResearchBarrack>(30, 30, 0));
    }

    bool research(const std::string& type) {

        Research* res = nullptr;;
        for (auto& r : research_for_research) {
            if (r->researchName() == type) {
                res = r.get();
                break;
            }
        }

        if (!res) {
            std::cerr << "Research failed: unknown research type.\n";
            return false;
        }

        if (base_.researched(type)) {
            std::cerr << "Research failed: has already been researched.\n";
            return false;
        }

        if (!base_.checkResearchCost(res)) {
            std::cerr << "Research failed: not enough resources.\n";
            return false;
        }

        base_.addResearch(res->clone());

        return true;
    }
};


class MoveUnitMediator {

private:
    GameField& field_;

public:

    MoveUnitMediator(GameField& field)
        : field_(field) {
    }

    bool moveUnit(int id, int x, int y) {

        Unit* u = field_.findById(id);

        if (!u || !u->isAlive()) {
            std::cerr << "Move failed: not exists alive unit with this id.\n";
            return false;
        }

        if (!field_.inBounds(x, y)) {
            std::cerr << "Move failed: end cell out of bounds.\n";
            return false;
        }

        if (!field_.isCellFree(x, y)) {
            std::cerr << "Move failed: end cell is occupated.\n";
            return false;
        }

        int dist = field_.range(u->x(), u->y(), x, y);
        if (dist != 1) {
            std::cerr << "Move failed: distantion isn't equal 1.\n";
            return false;
        }

        const auto ter = field_.getTerrain(x, y);
        if (!ter) return false;

        int move_cost = ter->tryEnter(u->unitType(), u->isFlying());
        if (move_cost == 0) {
            std::cerr << "Move failed: this unit can't move on this cell.\n";
            return false;
        }

        if (move_cost > u->getMoveSpeed().curMs()) return false;
        u->setPosition(x, y);
        u->wasteMovement(move_cost);

        return field_.moveUnit(u->x(), u->y(), x, y);

    }
};


class AttackUnitMediator {

private:
    GameField& field_;

public:

    AttackUnitMediator(GameField& field)
        : field_(field) {
    }

    bool attackUnit(int attacker_id, int target_id) {

        Unit* attacker = field_.findById(attacker_id);

        Unit* target = field_.findById(target_id);

        if (!attacker || !attacker->isAlive()) {
            std::cerr << "Attack failed: not exists alive attacker with this id.\n";
            return false;
        }

        if (!target || !target->isAlive()) {
            std::cerr << "Attack failed: not exists alive target with this id.\n";
            return false;
        }

        if (attacker->haveProhibitions()) {
            std::cerr << "Attack failed: attacker have prohibitions.\n";
            return false;
        }

        int dist = field_.range(attacker->x(), attacker->y(), target->x(), target->y());
        if (dist > attacker->getAttack().attackRange()) {
            std::cerr << "Attack failed: target out of attacker attack range.\n";
            return false;
        }
        if (field_.generateRandomNumber1_100() <= target->getEvasion().baseEvasion() + field_.getTerrain(target->x(), target->y())->getEvasionBonus(dist)) {
            std::cerr << "Attack missed.\n";
            return false;
        }

        return field_.attackUnit(*attacker, *target);
    }

};


class HealUnitMediator {

private:
    GameField& field_;

public:

    HealUnitMediator(GameField& field)
        : field_(field) {
    }

    bool healUnit(int healer_id, int target_id) {

        Unit* healer = field_.findById(healer_id);

        Unit* target = field_.findById(target_id);

        if (!healer || !healer->isAlive()) {
            std::cerr << "Heal failed: not exists alive healer with this id.\n";
            return false;
        }

        if (!target || !target->isAlive()) {
            std::cerr << "Heal failed: not exists alive target with this id.\n";
            return false;
        }

        if (healer->haveProhibitions()) {
            std::cerr << "Heal failed: healer have prohibitions.\n";
            return false;
        }

        auto* healer_ = dynamic_cast<CanHeal*>(healer);
        if (!healer_) {
            std::cerr << "Heal failed: unit can't heal.\n";
            return false;
        }

        if (field_.range(healer->x(), healer->y(), target->x(), target->y() > healer_->healRange())) return false;

        return field_.healUnitAt(healer->x(), healer->y(), target->x(), target->y());
    }

};


class HexUnitMediator {

private:
    GameField& field_;

public:

    HexUnitMediator(GameField& field)
        : field_(field) {
    }

    bool hexUnit(int hexer_id, int target_id) {

        Unit* hexer = field_.findById(hexer_id);

        Unit* target = field_.findById(target_id);

        if (!hexer || !hexer->isAlive()) {
            std::cerr << "Hex failed: not exists alive hexer with this id.\n";
            return false;
        }

        if (!target || !target->isAlive()) {
            std::cerr << "Hex failed: not exists alive target with this id.\n";
            return false;
        }

        if (hexer->haveProhibitions()) {
            std::cerr << "Hex failed: hexer have prohibitions.\n";
            return false;
        }

        auto* hexer_ = dynamic_cast<CanHex*>(hexer);
        if (!hexer_) {
            std::cerr << "Hex failed: unit can't hex.\n";
            return false;
        }

        if (field_.range(hexer->x(), hexer->y(), target->x(), target->y() > hexer_->hexRange())) return false;

        return field_.healUnitAt(hexer->x(), hexer->y(), target->x(), target->y());

    }

};


class InteractWithObjectMediator {

private:
    GameField& field_;


public:

    InteractWithObjectMediator(GameField& field)
        : field_(field) {
    }

    bool interactWithObject(int id) {

        Unit* u = field_.findById(id);

        if (!u || !u->isAlive())  {
            std::cerr << "Interact failed: not exists alive unit with this id.\n";
            return false;
        }

        NeutralObjects* obj = field_.neutralObjectAt(u->x(), u->y());
        if (!obj || obj->trigerType() != TrigerType::onCommand) {
            std::cerr << "Interact failed: not exists neutral object on unit's cell.\n";
            return false;
        }

        return field_.interactWithObjectAt(u->x(), u->y());
    }

};

class UnitInfoMediator {

private:
    GameField& field_;
 

public:

    UnitInfoMediator(GameField& field)
        : field_(field) {
    }

    std::string unitInfo(int id) const {
        const Unit* u = field_.findById(id);
        if (!u) return "unit " + std::to_string(id) + " not found";
        std::ostringstream os;
        os << "Unit #" << id << " " << u->typeName()
            << " at (" << u->x() << "," << u->y() << ")"
            << " HP=" << u->getHealth().curHp() << "/" << u->getHealth().maxHp()
            << " armor=" << u->getArmor().armorHp()
            << " evasion=" << u->getEvasion().baseEvasion()
            << " movespeed=" << u->getMoveSpeed().curMs() << "/" << u->getMoveSpeed().maxMs()
            << " dmg=" << u->getAttack().damage()
            << " atck_range=" << u->getAttack().attackRange();
        return os.str();
    }

};

class BaseInfoMediator {

private:

    Base& base_;

public:

    BaseInfoMediator(Base& base)
        : base_(base) {
    }

    std::string baseInfo() const {
        std::ostringstream os;
        os << "Base HP=" << base_.health() << "/" << base_.maxHealth()
            << " alive=" << base_.aliveCount() << "/" << base_.maxUnits()
            << " dead=" << base_.deadCount()
            << " wood=" << base_.wood()
            << " metal=" << base_.metal()
            << " magic=" << base_.magic();
        return os.str();
    }

};

class FieldViewMediator {

private:
    GameField& field_;

    static const char* bgForTerrain(TerrainType t) {
        switch (t) {
        case TerrainType::Plain:    return "\033[102m"; // зелёный — трава
        case TerrainType::Forest:   return "\033[42m"; // тёмный — лес
        case TerrainType::Swamp:    return "\033[44m"; // циан — болото
        case TerrainType::Mountain: return "\033[47m"; // белый/серый — горы
        }
        return "\033[40m";
    }

    static char symbolForObject(const NeutralObjects& obj) {
        if (dynamic_cast<const GoldChest*>(&obj))   return '$';
        if (dynamic_cast<const Trap*>(&obj))        return '^';
        if (dynamic_cast<const AltarOfPower*>(&obj))return 'A';
        if (dynamic_cast<const EnergySource*>(&obj))return 'E';
        return '?';
    }

    static char symbolForBuilding(const Building& b) {
        if (dynamic_cast<const Barrack*>(&b))   return 'b';
        if (dynamic_cast<const Wall*>(&b))        return 'w';
        return '?';
    }

public:

    FieldViewMediator(GameField& field)
        : field_(field) {
    }

    std::string fieldView() const {

        std::ostringstream os;
        const int W = field_.getWidth();
        const int H = field_.getHeight();
        const char* RESET = "\033[0m";

        for (int x = 0; x <= W + 1; ++x) os << 'x';
        os << '\n';

        for (int y = 0; y < H; ++y) {
            os << 'x';
            for (int x = 0; x < W; ++x) {
                const Terrain* t = field_.getTerrain(x, y);
                os << (t ? bgForTerrain(t->terrainName()) : "\033[49m");

                char ch = ' ';
                if (const Unit* u = field_.whoInPosition(x, y)) ch = u->typeName()[0];
                else if (const NeutralObjects* o = field_.neutralObjectAt(x, y)) {
                    ch = symbolForObject(*o);
                }
                else if (const Building* b = field_.buildingAt(x, y)) {
                    ch = symbolForBuilding(*b);
                }
                else if (const Base* b = field_.baseAt(x, y)) {
                    ch = 'B';
                }
                os << ch << RESET;
            }
            os << 'x' << '\n';
        }

        for (int x = 0; x <= W + 1; ++x) os << 'x';
        os << '\n';

        return os.str();

    }

};