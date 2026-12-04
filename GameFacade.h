#pragma once
#include <iostream>
#include <sstream>

#include "GameField.h"
#include "Base.h"

#include "MainMediator.h"

#include "Command.h"


class CommandHehehehendler;



class GameFacade {

private:

	GameField& field_;

	CreateUnitMediator create_mediator_;
	AttackUnitMediator attack_mediator_;
	HealUnitMediator heal_mediator_;
	HexUnitMediator hex_mediator_;
	MoveUnitMediator move_mediator_;
	InteractWithObjectMediator interact_mediator_;
	BuildMediator build_mediator_;
	ResearchMediator research_mediator_;
	UnitInfoMediator unit_info_mediator_;
	BaseInfoMediator base_info_mediator_;
	FieldViewMediator field_view_mediator_;

	std::unique_ptr<CommandHehehehendler> first_handler_;

public:
	
	GameFacade(GameField& field) : field_(field), create_mediator_(field,*field.getBases().front().get()),
		attack_mediator_(field), heal_mediator_(field), hex_mediator_(field), move_mediator_(field),
		interact_mediator_(field), unit_info_mediator_(field), base_info_mediator_(*field.getBases().front().get()),
		build_mediator_(field, *field.getBases().front().get()), research_mediator_(*field.getBases().front().get()),
		field_view_mediator_(field) {};

	~GameFacade();


	bool createUnit(const std::string& type, int x, int y) {

		return create_mediator_.createUnit(type, x, y);

	}

	bool build(const std::string& type, int x, int y) {

		return build_mediator_.build(type, x, y);
	}

	bool research(const std::string& type) {

		return research_mediator_.research(type);

	}

	bool moveUnit(int id, int x, int y) {

		return move_mediator_.moveUnit(id, x, y);

	}

	bool attackUnit(int attacker_id, int target_id) {

		return attack_mediator_.attackUnit(attacker_id, target_id);

	}

	bool interactWithObject(int id) {

		return interact_mediator_.interactWithObject(id);

	}

	bool healUnit(int healer_id, int target_id) {
		return heal_mediator_.healUnit(healer_id, target_id);
	}

	bool hexUnit(int hexer_id, int target_id) {
		return hex_mediator_.hexUnit(hexer_id, target_id);
	}

	std::string unitInfo(int id) const {
		return unit_info_mediator_.unitInfo(id);
	}

	std::string baseInfo() const {
		return base_info_mediator_.baseInfo();
	}

	std::string fieldView() const {

		return field_view_mediator_.fieldView();

	}

	void setHandler(std::unique_ptr<CommandHehehehendler> handler);

	CommandResult processInput(const std::string& line);

};