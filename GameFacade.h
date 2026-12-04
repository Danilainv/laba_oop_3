#pragma once
#include <iostream>
#include <sstream>

#include "enumUnitType.h"

#include "GameField.h"
#include "Base.h"

#include "KnightCreator.h"
#include "LightArcherCreator.h"
#include "ValkyrieCreator.h"
#include "PriestCreator.h"
#include "WarlockCreator.h"
#include "FireMageCreator.h"
#include "SpearmanCreator.h"
#include "HeavyArcherCreator.h"

#include "PlainTerrain.h"
#include "ForestTerrain.h"
#include "SwampTerrain.h"
#include "MountainTerrain.h"

#include "GoldChest.h"
#include "Trap.h"
#include "AltarOfPower.h"
#include "EnergySource.h"

#include "Barrack.h"
#include "Wall.h"

#include "NeutralObjectsOperators.h"

#include "BuildMediator.h"
#include "ResearchMediator.h"


class GameFacade {

private:

	GameField& field;
	Base& base;

	BuildMediator build_mediator_;
	ResearchMediator research_mediator_;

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

	static const int OFFX = 2;
	static const int OFFY = 2;

public:

	GameFacade(GameField& field_, Base& base_) : field(field_), base(base_), build_mediator_(field_,base_), research_mediator_(base_) {};


	bool createUnit(const std::string& type, int x, int y) {

		auto creator = makeCreator(type);
		if (!creator) return false;

		bool check = field.checkAddUnit(x, y);
		if (!check) return false;

		auto unit = base.createUnit(*creator, x, y);
		if (!unit) return false;
			
		if (auto rejected = field.addUnitOnField(std::move(unit), x, y)) {
			base.failCreate(rejected.get()); // Вам нужно вернуть failCreate в Base!
			return false;
		}

		return true;

	}

	bool build(const std::string& type, int x, int y) {

		return build_mediator_.build(type, x, y);
	}

	bool research(const std::string& type) {

		return research_mediator_.research(type);

	}

	bool moveUnit(int id, int x, int y) {
		Unit* u = field.findById(id);
		if (!u || !u->isAlive()) return false;
		return field.moveUnit(u->x(), u->y(), x, y);
	}

	bool attackUnit(int attacker_id, int target_id) {
		Unit* attacker = field.findById(attacker_id);
		Unit* target = field.findById(target_id);
		if (!attacker || !attacker->isAlive()) return false;
		if (!target || !target->isAlive()) return false;
		return field.attackUnit(*attacker, *target);
	}

	bool interactWithObject(int id) {
		Unit* u = field.findById(id);
		if (!u || !u->isAlive()) return false;
		return field.interactWithObjectAt(u->x(), u->y());
	}

	bool healUnit(int healer_id, int target_id) {
		Unit* healer = field.findById(healer_id);
		Unit* target = field.findById(target_id);
		if (!healer || !healer->isAlive()) return false;
		if (!target || !target->isAlive()) return false;
		return field.healUnitAt(healer->x(), healer->y(), target->x(), target->y());
	}

	bool hexUnit(int hexer_id, int target_id) {
		Unit* hexer = field.findById(hexer_id);
		Unit* target = field.findById(target_id);
		if (!hexer || !hexer->isAlive()) return false;
		if (!target || !target->isAlive()) return false;
		return field.hexUnitAt(hexer->x(), hexer->y(), target->x(), target->y());
	}

	std::string unitInfo(int id) const {
		const Unit* u = field.findById(id);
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

	std::string baseInfo() const {
		std::ostringstream os;
		os << "Base HP=" << base.health() << "/" << base.maxHealth()
			<< " alive=" << base.aliveCount() << "/" << base.maxUnits()
			<< " dead=" << base.deadCount()
			<< " wood=" << base.wood()
			<< " metal=" << base.metal()
			<< " magic=" << base.magic();
		return os.str();
	}

	std::string fieldView() const {

		std::ostringstream os;
		const int W = field.getWidth();
		const int H = field.getHeight();
		const char* RESET = "\033[0m";

		for (int x = 0; x <= W + 1; ++x) os << 'x';
		os << '\n';

		for (int y = 0; y < H; ++y) {
			os << 'x';
			for (int x = 0; x < W; ++x) {
				const Terrain* t = field.getTerrain(x, y);
				os << (t ? bgForTerrain(t->terrainName()) : "\033[49m");

				char ch = ' ';
				if (const Unit* u = field.whoInPosition(x, y)) ch = u->typeName()[0];
				else if (const NeutralObjects* o = field.neutralObjectAt(x, y)) {
					ch = symbolForObject(*o);
				}
				else if (const Building* b = field.buildingAt(x, y)) {
					ch = symbolForBuilding(*b);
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