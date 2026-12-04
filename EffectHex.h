#pragma once
#include "StatusEffects.h"


class HexEffect : public StatusEffect {

public:

	HexEffect(int duration) : StatusEffect(duration) {}

	EffectType getType() const override {
		return EffectType::Hex;
	}

	bool prohibitActions() const { 
		if (duration_ > 0) return true;
		else return false;
	}

	std::unique_ptr<StatusEffect> clone() const override {
		return std::make_unique<HexEffect>(*this);
	}

};
