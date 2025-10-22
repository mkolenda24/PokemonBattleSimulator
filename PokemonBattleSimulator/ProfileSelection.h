#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include <ranges>   // U¿ywane do walidacji znaków w nazwie u¿ytkownika
#include <cctype>   // U¿ywane do sprawdzania typu znaków (np. isalnum)
#include "Button.h"

class ProfileSelection {
public:
    ProfileSelection();

    // Uruchamia modalne okno, które pozwala u¿ytkownikowi wpisaæ nazwê profilu.
    // Zwraca wprowadzon¹ nazwê, lub pusty string jeœli okno zostanie zamkniête.
    std::string run();

private:
    // Obs³uga zdarzeñ (klawiatura, mysz itp.)
    void handleEvents();

    // Renderowanie elementów UI w oknie
    void render();

    // Waliduje nazwê u¿ytkownika — sprawdza poprawnoœæ znaków i d³ugoœæ
    bool validateUsername(const std::string& username);

    sf::RenderWindow window;      // Okno modalne do wpisywania nazwy
    sf::Font font;                // Czcionka do tekstów
    sf::Text titleText;           // Tekst tytu³owy np. "Enter Profile Name"
    sf::Text inputText;           // Tekst wyœwietlaj¹cy aktualne wpisywane znaki
    sf::Text cursor;              // Migaj¹cy kursor tekstowy
    Button confirmButton;         // Przycisk potwierdzenia wyboru

    std::string username_input;   // Aktualny tekst wpisywany przez u¿ytkownika
    bool confirmed = false;       // Flaga, czy u¿ytkownik zatwierdzi³ wpis

    // Zegar do animacji kursora (np. miganie co pó³ sekundy)
    sf::Clock cursorClock;
    bool showCursor = true;       // Czy kursor jest aktualnie widoczny
};
