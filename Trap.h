#pragma once

#include <memory>
#include "NeutralObjects.h"
#include "enumDamageType.h"
#include "NeutralObjectsOperators.h"
#include "Unit.h"


class Trap : public NeutralObjects {

	int trap_damage;
	DamageType trap_type;

public:

	Trap(int x = 0, int y = 0, int damage = 10, int count = 1, DamageType type = DamageType::Physical) : NeutralObjects(x, y, count),
		trap_damage(damage), trap_type(type) {
	}

	virtual ~Trap() = default;


	void interact(Unit& unit) override {
		if (count_<=0) return;
		unit.takeDamage(trap_damage, trap_type);
		count_--;
	}

	TrigerType trigerType() const override {
		return TrigerType::onEnter;
	}

	void applyTo(Unit& unit) override {
		unit - *this;
	}

	std::unique_ptr<NeutralObjects> clone() const override {
		return std::make_unique<Trap>(*this);
	}

};