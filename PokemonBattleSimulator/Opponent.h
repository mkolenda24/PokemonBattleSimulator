#pragma once
#include "DifficultySelectionWindow.h" 

class Pokemon;
class Game;

class Opponent {
public:
    // Konstruktor: ustawia poziom trudnoœci AI
    Opponent(DifficultySelectionWindow::Difficulty level);

    // G³ówna funkcja decyzyjna AI
    // Na podstawie stanu w³asnego Pokemona, przeciwnika i gry wybiera akcjê
    // Zwraca int - prawdopodobnie indeks ruchu lub kod akcji
    int chooseAction(const Pokemon& self, const Pokemon& opponent, const Game& game);

private:
    DifficultySelectionWindow::Difficulty difficulty; // Poziom trudnoœci AI

    // Prywatne metody implementuj¹ce logikê wyboru akcji dla ró¿nych poziomów trudnoœci

    // Logika dla ³atwego poziomu - prostsza, np. losowy wybór ruchu
    int chooseEasyAction(const Pokemon& self) const;

    // Logika dla œredniego poziomu - mo¿e uwzglêdnia pewne strategie
    int chooseMediumAction(const Pokemon& self, const Pokemon& opponent, const Game& game) const;

    // Logika dla trudnego poziomu - najbardziej zaawansowana AI z pe³nym dostêpem do stanu gry
    int chooseHardAction(const Pokemon& self, const Pokemon& opponent, const Game& game) const;
};
