#pragma once

#include <string>
#include <memory>

class Battle;
class Pokemon;

// Typy u¿ywane w atakach
enum class PokemonType {
    Normal, Fire, Water, Grass, Electric, Ice, Fighting, Poison, Ground,
    Flying, Psychic, Bug, Rock, Dragon, Dark, Steel, Fairy
};

enum class StatusCondition {
    None,
    Poisoned,
    Paralyzed,
    Burned
};

// Klasa bazowa dla ka¿dego typu ataku
class Attack {
public:
    virtual ~Attack() = default;

    std::string name;
    PokemonType type;
    int accuracy;
    int priority;

    // G³ówna metoda do wykonania ataku
    virtual void execute(Battle& battle, Pokemon& attacker, Pokemon& defender) = 0;

    // Klonowanie wymagane dla kopiowania ataków (np. kopiowanie Pokemonów)
    virtual std::unique_ptr<Attack> clone() const = 0;

protected:
    Attack(const std::string& n, PokemonType t, int acc, int prio)
        : name(n), type(t), accuracy(acc), priority(prio) {
    }
};

// Ataki zadaj¹ce obra¿enia
class DamagingAttack : public Attack {
public:
    int power;

    DamagingAttack(const std::string& n, PokemonType t, int acc, int pwr, int prio = 0)
        : Attack(n, t, acc, prio), power(pwr) {
    }

    void execute(Battle& battle, Pokemon& attacker, Pokemon& defender) override;

    std::unique_ptr<Attack> clone() const override {
        return std::make_unique<DamagingAttack>(*this);
    }
};

// Ataki nak³adaj¹ce status
class StatusEffectAttack : public Attack {
public:
    StatusCondition effectToApply;

    StatusEffectAttack(const std::string& n, PokemonType t, int acc, StatusCondition effect, int prio = 0)
        : Attack(n, t, acc, prio), effectToApply(effect) {
    }

    void execute(Battle& battle, Pokemon& attacker, Pokemon& defender) override;

    std::unique_ptr<Attack> clone() const override {
        return std::make_unique<StatusEffectAttack>(*this);
    }
};