#pragma once
#include "Command.h"
#include "GameFacade.h"
#include <string>


class CreateUnitCommand : public Command {

    std::string type_;
    int x_, y_;

public:

    CreateUnitCommand(const std::string& type, int x, int y)
        : type_(type), x_(x), y_(y) {
    }

    CommandResult execute(GameFacade& facade) override {
        bool poidet = facade.createUnit(type_, x_, y_);
        return { poidet, poidet? "" : "create failed" };
    }

    std::string name() const override { return "create unit"; }

};

class BuildCommand : public Command {

    const std::string& type_;
    int x_, y_;

public:

    BuildCommand(const std::string& type, int x, int y)
        : type_(type), x_(x), y_(y) {
    }

    CommandResult execute(GameFacade& facade) override {

        bool poidet = facade.build(type_, x_, y_);
        return { poidet, poidet ? "" : "build failed" };

    }

    std::string name() const override { return "build"; }

};

class ResearchCommand : public Command {

    const std::string& type_;

public:

    ResearchCommand(const std::string& type)
        : type_(type) {
    }

    CommandResult execute(GameFacade& facade) override {

        bool poidet = facade.research(type_);
        return { poidet, poidet ? "" : "research failed" };

    }

    std::string name() const override { return "research"; }

};


class MoveUnitCommand : public Command {

    int id_;
    int x_, y_;

public:

    MoveUnitCommand(int id, int x, int y)
        : id_(id), x_(x), y_(y) {
    }

    CommandResult execute(GameFacade& facade) override {

        bool poidet = facade.moveUnit(id_, x_, y_);
        return { poidet, poidet ? "" : "move failed" };

    }

    std::string name() const override { return "Move unit"; }

};


class AttackCommand : public Command {

    int attacker_id_;
    int target_id_;

public:

    AttackCommand(int attacker_id, int target_id)
        : attacker_id_(attacker_id), target_id_(target_id){
    }

    CommandResult execute(GameFacade& facade) override {

        bool poidet = facade.attackUnit(attacker_id_, target_id_);
        return { poidet, poidet ? "" : "attack failed" };

    }

    std::string name() const override { return "Attack unit"; }

};


class HealCommand : public Command {

    int healer_id_;
    int target_id_;

public:

    HealCommand(int healer_id, int target_id)
        : healer_id_(healer_id), target_id_(target_id) {
    }

    CommandResult execute(GameFacade& facade) override {

        bool poidet = facade.healUnit(healer_id_, target_id_);
        return { poidet, poidet ? "" : "heal failed" };

    }

    std::string name() const override { return "Heal unit"; }

};


class HexCommand : public Command {

    int hexer_id_;
    int target_id_;

public:

    HexCommand(int hexer_id, int target_id)
        : hexer_id_(hexer_id), target_id_(target_id) {
    }

    CommandResult execute(GameFacade& facade) override {

        bool poidet = facade.hexUnit(hexer_id_, target_id_);
        return { poidet, poidet ? "" : "hex failed" };

    }

    std::string name() const override { return "Hex unit"; }

};


class InteractWithObjectCommand : public Command {

    int id_;

public:

    InteractWithObjectCommand(int id)
        : id_(id) {
    }

    CommandResult execute(GameFacade& facade) override {

        bool poidet = facade.interactWithObject(id_);
        return { poidet, poidet ? "" : "interact with object failed" };

    }

    std::string name() const override { return "interact with object"; }

};


class UnitInfoCommand : public Command {

    int id_;

public:

    UnitInfoCommand(int id)
        : id_(id) {
    }

    CommandResult execute(GameFacade& facade) override {

        return { true , facade.unitInfo(id_) };

    }

    std::string name() const override { return "unit info"; }

};


class BaseInfoCommand : public Command {


public:

    BaseInfoCommand() {
    }

    CommandResult execute(GameFacade& facade) override {

        return { true , facade.baseInfo() };

    }

    std::string name() const override { return "base info"; }

};


class FieldViewCommand : public Command {


public:

    FieldViewCommand() {
    }

    CommandResult execute(GameFacade& facade) override {

        return { true , facade.fieldView() };

    }

    std::string name() const override { return "field view"; }

};
