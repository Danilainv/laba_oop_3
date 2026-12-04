#pragma once

#include <memory>
#include "NeutralObjects.h"
#include "NeutralObjectsOperators.h"
#include "Unit.h"



class EnergySource : public NeutralObjects {


public:

	EnergySource(int x = 0, int y = 0, int count = 3) : NeutralObjects(x, y, count) {
	}

	virtual ~EnergySource() = default;

	void interact(Unit& unit) override {
		if (count_ <= 0) return;
		unit.refreshHp();
		count_--;
	}

	TrigerType trigerType() const override {
		return TrigerType::onCommand;
	}

	void applyTo(Unit& unit) override {
		unit / *this;
	}

	std::unique_ptr<NeutralObjects> clone() const override {
		return std::make_unique<EnergySource>(*this);
	}

	
};
