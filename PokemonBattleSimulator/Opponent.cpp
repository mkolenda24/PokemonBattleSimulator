#include "Opponent.h"
#include <vector>
#include <algorithm>
#include "Game.h"       
#include "Pokemon.h"    


// Konstruktor: inicjalizuje poziom trudnoœci AI
Opponent::Opponent(DifficultySelectionWindow::Difficulty level) : difficulty(level) {}

// G³ówna funkcja wyboru akcji - wywo³uje odpowiedni¹ metodê w zale¿noœci od poziomu trudnoœci
int Opponent::chooseAction(const Pokemon& self, const Pokemon& opponent, const Game& game) {
    switch (difficulty) {
    case DifficultySelectionWindow::Difficulty::Easy:
        return chooseEasyAction(self);
    case DifficultySelectionWindow::Difficulty::Medium:
        return chooseMediumAction(self, opponent, game);
    case DifficultySelectionWindow::Difficulty::Hard:
        return chooseHardAction(self, opponent, game);
    default:
        // Domyœlnie wybiera najprostszy poziom
        return chooseEasyAction(self);
    }
}

// Logika dla ³atwego poziomu: wybór losowego ruchu spoœród dostêpnych
int Opponent::chooseEasyAction(const Pokemon& self) const {
    if (self.attacks.empty()) return -1; // Brak dostêpnych ataków
    return rand() % self.attacks.size(); // Losowy indeks ataku
}

// Logika dla œredniego poziomu: wybiera spoœród ruchów super efektywnych, jeœli s¹ dostêpne
int Opponent::chooseMediumAction(const Pokemon& self, const Pokemon& opponent, const Game& game) const {
    if (self.attacks.empty()) return -1;

    std::vector<int> superEffectiveMoves;
    // Sprawdza skutecznoœæ ka¿dego ruchu wzglêdem typu przeciwnika
    for (size_t i = 0; i < self.attacks.size(); ++i) {
        if (game.getEffectiveness(self.attacks[i]->type, opponent.type) > 1.f) {
            superEffectiveMoves.push_back(static_cast<int>(i));
        }
    }

    // Jeœli s¹ ruchy super efektywne, wybiera losowy spoœród nich
    if (!superEffectiveMoves.empty()) {
        return superEffectiveMoves[rand() % superEffectiveMoves.size()];
    }

    // W przeciwnym razie wybiera losowo spoœród wszystkich (³atwy poziom)
    return chooseEasyAction(self);
}

// Logika dla trudnego poziomu: wybiera ruch z najwiêkszym potencja³em obra¿eñ
int Opponent::chooseHardAction(const Pokemon& self, const Pokemon& opponent, const Game& game) const {
    if (self.attacks.empty()) return -1;

    int bestMoveIndex = -1;
    float maxDamagePotential = -1.0f;

    // Iteruje po wszystkich atakach
    for (size_t i = 0; i < self.attacks.size(); ++i) {
        const auto& attack = self.attacks[i];
        // Dynamiczne rzutowanie na DamagingAttack, aby sprawdziæ czy atak zadaje obra¿enia
        if (const DamagingAttack* damagingAttack = dynamic_cast<const DamagingAttack*>(attack.get())) {
            // Oblicza efektywnoœæ ruchu przeciw typowi przeciwnika
            float effectiveness = game.getEffectiveness(damagingAttack->type, opponent.type);

            // Pomija ruchy które nie zadaj¹ obra¿eñ (np. brak efektywnoœci)
            if (effectiveness < 0.1f) continue;

            // Szacuje potencjalne obra¿enia
            float damagePotential = static_cast<float>(damagingAttack->power) * effectiveness;

            // Aktualizuje najlepszy ruch jeœli ten ma wiêkszy potencja³
            if (damagePotential > maxDamagePotential) {
                maxDamagePotential = damagePotential;
                bestMoveIndex = static_cast<int>(i);
            }
        }
    }

    // Jeœli nie znaleziono dobrego ruchu, wybiera losowo (³atwy poziom)
    if (bestMoveIndex == -1) {
        return chooseEasyAction(self);
    }

    // Zwraca indeks najlepszego ruchu
    return bestMoveIndex;
}
