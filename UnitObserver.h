#pragma once

class Unit;

class UnitObserver {

public:
	virtual ~UnitObserver() = default;
	virtual void onUnitCreated(Unit&) = 0;
	virtual void onUnitDestroyed(Unit&) = 0;
	virtual void onUnitGetDamage(Unit&) = 0;
};