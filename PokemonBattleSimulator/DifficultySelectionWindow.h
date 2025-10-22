#pragma once

#include <SFML/Graphics.hpp>
#include "Button.h" 

class DifficultySelectionWindow {
public:
    // Definicja poziomów trudnoœci
    enum class Difficulty { None, Easy, Medium, Hard };

    DifficultySelectionWindow(); // Konstruktor
    Difficulty show();            // Metoda wyœwietlaj¹ca okno i zwracaj¹ca wybran¹ trudnoœæ

private:
    sf::RenderWindow window;      // Okno SFML
    Button easyButton;            // Przycisk "Easy"
    Button mediumButton;          // Przycisk "Medium"
    Button hardButton;            // Przycisk "Hard"
    Button exitButton;            // Przycisk "Exit"
    sf::Text questionText;        // Tekst pytania "Wybierz poziom trudnoœci"
    Difficulty selectedDifficulty; // Przechowuje wybran¹ trudnoœæ
    sf::Font font;                // Czcionka u¿ywana do tekstów i przycisków
};
