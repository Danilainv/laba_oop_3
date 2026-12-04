#pragma once

class Unit;

class InteractionStrategy {

public:

	virtual ~InteractionStrategy() = default;

	virtual void apply(Unit& unit) = 0;

	virtual std::unique_ptr<InteractionStrategy> clone() const = 0;

};