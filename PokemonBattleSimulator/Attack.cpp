#include "Attack.h"
#include "Battle.h"
#include "Pokemon.h"
#include "Game.h"

#include <iostream>
#include <cstdlib>
#include <ctime>

// Wykonanie ataku zadaj¹cego obra¿enia
void DamagingAttack::execute(Battle& battle, Pokemon& attacker, Pokemon& defender) {
    // Sprawdzenie trafienia na podstawie celnoœci
    if ((rand() % 100) >= accuracy) {
        battle.reportMiss(&attacker);
        return;
    }

    // Krytyczne trafienie (1 na 16 szans)
    bool isCritical = (rand() % 16) == 0;
    float critMultiplier = isCritical ? 1.5f : 1.0f;

    // Efektywnoœæ zale¿na od typu
    float effectiveness = battle.getGamePtr()->getEffectiveness(type, defender.type);

    // Obliczenie obra¿eñ (prosty wzór)
    int damage = static_cast<int>((power / 4.0f) * effectiveness * critMultiplier);

    // Przekazanie informacji do systemu walki
    battle.reportDamage(&defender, damage, isCritical, effectiveness);
}

// Wykonanie ataku nak³adaj¹cego status
void StatusEffectAttack::execute(Battle& battle, Pokemon& attacker, Pokemon& defender) {
    // Pokemon ju¿ ma status — nie mo¿na nak³adaæ nowego
    if (defender.getStatus() != StatusCondition::None) {
        battle.reportFailure();
        return;
    }

    // Sprawdzenie trafienia
    if ((rand() % 100) >= accuracy) {
        battle.reportMiss(&attacker);
        return;
    }

    // Zastosowanie statusu i zg³oszenie efektu
    defender.setStatus(effectToApply);
    battle.reportStatusEffect(&defender, effectToApply);
}
