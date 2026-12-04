#pragma once

#include <memory>
#include "enumTrigerType.h"

class Unit;

class NeutralObjects {

protected:

	int pos_x;
	int pos_y;
	int count_;

public:

	NeutralObjects(int x = 0, int y = 0, int count = 0) : pos_x(x) , pos_y(y), count_(count) {}

	virtual ~NeutralObjects() = default;

	int x() const { return pos_x; }
	int y() const { return pos_y; }
	void setPosition(int x, int y) {
		pos_x = x;
		pos_y = y;
	}

	virtual TrigerType trigerType() const = 0;

	virtual void interact(Unit& unit) = 0;

	virtual void applyTo(Unit& unit) = 0;

	virtual bool isConsumed() const { 
		if (count_ <= 0) return true;
		return false;
	}
	
	virtual std::unique_ptr<NeutralObjects> clone() const = 0;

};