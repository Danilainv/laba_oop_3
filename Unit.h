#pragma once
#include "Health.h"
#include "Armor.h"
#include "Attack.h"
#include "MoveSpeed.h"
#include "Evasion.h"
#include "StatusEffects.h"
#include "UnitObserver.h"
#include "enumUnitType.h"

#include <vector>
#include <string>
#include <memory>
#include <algorithm>

class Base;

inline int const base_unit_max_hp = 1;
inline int const base_unit_armor_hp = 1;
inline int const base_unit_armor_effect = 50;
inline int const base_unit_damage = 1;
inline int const base_unit_attack_range = 1;
inline DamageType const base_unit_damage_type = DamageType::Physical;
inline int const base_unit_evasion = 0;
inline int const base_unit_max_ms = 1;


class Unit {

    protected:

	    Health unit_hp;
	    Armor unit_armor;
	    Attack unit_attack;
        MoveSpeed unit_ms;
        Evasion unit_evasion;
        std::vector<std::unique_ptr<StatusEffect>> unit_status_effects;
        std::vector<UnitObserver*> observers;
        Base* unit_owner;

        int id_;

        int pos_x;
        int pos_y;

	public:

        Unit(int maxHp = base_unit_max_hp,
            int armorHp = base_unit_armor_hp,
            int armorEffect = base_unit_armor_effect,
            int damage = base_unit_damage,
            int attackRange = base_unit_attack_range,
            DamageType type = base_unit_damage_type,
            int evasion = base_unit_evasion,
            int max_ms = base_unit_max_ms)
            : unit_hp(maxHp)
            , unit_armor(armorHp, armorEffect)
            , unit_attack(damage, attackRange, type)
            , unit_ms(max_ms)
            , unit_evasion(evasion)
            , pos_x(0), pos_y(0)
            , unit_owner(nullptr) {
        }

        void setPosition(int x, int y) { 
            pos_x = x; pos_y = y; }

        void setOwner(Base* base) {
            unit_owner = base;
        }

        void setId(int id) {
            id_ = id;
        }

        const Health& getHealth() const {
            return unit_hp;
        }

        const Armor& getArmor() const {
            return unit_armor;
        }

        const Attack& getAttack() const {
            return unit_attack;
        }

        const Evasion& getEvasion() const {
            return unit_evasion;
        }

        const MoveSpeed& getMoveSpeed() const {
            return unit_ms;
        }

        MoveSpeed& getMoveSpeed() {
            return unit_ms;
        }

        bool isAlive() const { 
            return !unit_hp.isZero(); 
        }

        virtual bool isFlying() const {
            return false;
        }

        int id() const {
            return id_;
        }

        virtual UnitType unitType() const = 0;

        int x() const {
            return pos_x;
        }

        int y() const {
            return pos_y;
        }

        Base* owner() const {
            return unit_owner;
        }

        void takeDamage(int taken_damage, DamageType type) {

            for (auto& ef : unit_status_effects) {
                taken_damage = ef->modifyIncomingDamage(taken_damage, type);
            }

            unit_hp.decrease(unit_armor.absorbDamage(taken_damage));

            if (!isAlive()) notifyDestroyed();

            removeExpiredEffects();
        }

        void receiveHeal(int taken_heal) {

            if (!isAlive()) return;

            for (auto& ef : unit_status_effects) {
                taken_heal = ef->modifyIncomingHeal(taken_heal);
            }
            
            unit_hp.increase(taken_heal);

            removeExpiredEffects();
        }

        void attackUnit(Unit& target) {
            if (!isAlive()) return;
            int damage = unit_attack.damage();
            DamageType type = unit_attack.damageType();
            for (const auto& ef : unit_status_effects)
                damage = ef->modifyOutgoingDamage(damage, type);
            target.takeDamage(damage, type);
        }

        void addEffect(std::unique_ptr<StatusEffect> effect) {
            
            if (!effect) return;

            for (auto& cur_ef : unit_status_effects) {

                if (cur_ef->getType() == effect->getType()) {
                    cur_ef->refreshEffect(*effect);
                    return;
                }

            }
            unit_status_effects.push_back(std::move(effect));
        }

        void removeEffectsByType(EffectType type) {
            unit_status_effects.erase(
                std::remove_if(unit_status_effects.begin(), unit_status_effects.end(),
                    [type](const auto& effect) {
                        return effect->getType() == type;
                    }),
                unit_status_effects.end()
            );
        }

        void removeExpiredEffects() {

            unit_status_effects.erase(
                std::remove_if(unit_status_effects.begin(), unit_status_effects.end(),
                    [](const auto& effect) {
                        return effect->isExpired();
                    }),
                unit_status_effects.end()
            );
        }

        void updateEffects() {

            for (auto& ef : unit_status_effects) {
                ef->onTurnedEnd();
            }
            removeExpiredEffects();
        }

        bool haveProhibitions() {
            for (auto& ef : unit_status_effects) {
                if (ef->prohibitActions()) return true;
            }
            return false;
        }

        void refreshMoveSpeed() {
            int cur_ms = unit_ms.maxMs();
            for (auto& ef : unit_status_effects) {
                cur_ms = ef->modifyCurrentMoveSpeed(cur_ms);
            }
            unit_ms.setCurMs(cur_ms);
        }

        void refreshHp() {
            if (!isAlive()) return;
            unit_hp.increase(unit_hp.maxHp());
        }

        void wasteMovement(int dist) {
            unit_ms.wasteCurMs(dist);
        } 

        virtual std::unique_ptr<Unit> clone() const = 0;

        virtual std::string typeName() const = 0;


        Unit(const Unit& other)
            : unit_hp(other.unit_hp)
            , unit_armor(other.unit_armor)
            , unit_attack(other.unit_attack)
            , unit_ms(other.unit_ms)
            , unit_evasion(other.unit_evasion)
            , pos_x(other.pos_x)
            , pos_y(other.pos_y)
            , id_(other.id_)
            , unit_owner(other.unit_owner){
            for (const auto& ef : other.unit_status_effects) {
                unit_status_effects.push_back(ef->clone());
            }
        }

        Unit& operator=(const Unit& other) {
            if (this != &other) {
                unit_hp = other.unit_hp;
                unit_armor = other.unit_armor;
                unit_attack = other.unit_attack;
                unit_evasion = other.unit_evasion;
                unit_ms = other.unit_ms;
                pos_x = other.pos_x;
                pos_y = other.pos_y;
                id_ = other.id_;
                unit_owner = other.unit_owner;
                unit_status_effects.clear();
                for (const auto& ef : other.unit_status_effects) {
                    unit_status_effects.push_back(ef->clone());
                }
                observers.clear();
            }
            return *this;
        }

        void attachObserver(UnitObserver* o) { 
            if (!o) return;
            if (std::find(observers.begin(), observers.end(), o) != observers.end()) return;
            observers.push_back(o); 
        }

        void detachObserver(UnitObserver* o) {
            auto it = std::find(observers.begin(), observers.end(), o);
            if (it == observers.end()) return;
            observers.erase(it);
        }

        void notifyCreated() {
            for (auto& o : observers) {
                o->onUnitCreated(*this);
            }
        }

        void notifyDestroyed() {
            for (auto& o : observers) {
                o->onUnitDestroyed(*this);
            }
        }

        void notifyGetDamage() {
            for (auto& o : observers) {
                o->onUnitGetDamage(*this);
            }
        }
};
