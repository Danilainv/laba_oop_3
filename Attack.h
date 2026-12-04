#pragma once
#include "enumDamageType.h"

class Attack {

	int damage_;
	int attack_range_;
	DamageType type_;

	public :

		Attack(int damage = 1, int attack_range = 1, DamageType type = DamageType::Physical)
			:damage_(damage), attack_range_(attack_range), type_(type) {
			if (this->attack_range_ < 1) this->attack_range_ = 1;
			if (this->damage_ < 1) this->damage_ = 1;
		}

		int damage() const {
			return damage_;
		}

		int attackRange() const {
			return attack_range_;
		}

		DamageType damageType() const {
			return type_;
		}

};