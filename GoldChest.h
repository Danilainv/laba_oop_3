#pragma once

#include <memory>
#include "NeutralObjects.h"
#include "NeutralObjectsOperators.h"
#include "Base.h"

class Unit;


class GoldChest : public NeutralObjects {

	int wood_amount;
	int metal_amount;
	int magic_amount;


public:

	GoldChest(int x = 0, int y = 0, int count = 1, int wood = 10, int metal = 10, int magic = 10) : NeutralObjects(x, y, count),
		wood_amount(wood), metal_amount(metal), magic_amount(magic) {
	}

	virtual ~GoldChest() = default;


	void interact(Unit& unit) override {
		if (count_ <= 0) return;
		Base* base = unit.owner();
		if (base == nullptr) return;
		base->addWood(wood_amount);
		base->addMetal(metal_amount);
		base->addMagic(magic_amount);
		wood_amount = 0;
		metal_amount = 0;
		magic_amount = 0;
		count_--;
	}

	TrigerType trigerType() const override {
		return TrigerType::onCommand;
	}

	void applyTo(Unit& unit) override {
		unit + *this;
	}

	std::unique_ptr<NeutralObjects> clone() const override {
		return std::make_unique<GoldChest>(*this);
	}

};