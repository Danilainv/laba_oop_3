#pragma once

#include <memory>
#include "NeutralObjects.h"
#include "NeutralObjectsOperators.h"
#include "enumDamageType.h"
#include "DamageBoostStrategy.h"
#include "DefenseBoostStrategy.h"
#include "InteractionStrategy.h"
#include "Unit.h"


class AltarOfPower : public NeutralObjects {

	int buff_duration;
	int buff_bonus;
	std::vector<std::unique_ptr<InteractionStrategy>> strategies_;
	

public:

	AltarOfPower(int x = 0, int y = 0,  int count = 5, int duration = 3, int bonus = 2) : NeutralObjects(x, y, count),
		buff_duration(duration), buff_bonus(bonus) {
		strategies_.push_back(std::make_unique<DefenseBoostStrategy>(duration, bonus));
		strategies_.push_back(std::make_unique<DamageBoostStrategy>(duration, bonus));
	}

	virtual ~AltarOfPower() = default;

	void interact(Unit& unit) override {
		if (count_ <= 0) return;
		for (auto& s : strategies_) {
			s->apply(unit);
		}
		count_--;
	}

	TrigerType trigerType() const override {
		return TrigerType::onCommand;
	}

	void applyTo(Unit& unit) override {
		unit * *this;
	}

	AltarOfPower(const AltarOfPower& other)
		: NeutralObjects(other), buff_duration(other.buff_duration), buff_bonus(other.buff_bonus) {
		for (const auto& s : other.strategies_) {
			strategies_.push_back(s->clone());
		}
	}

}; 
