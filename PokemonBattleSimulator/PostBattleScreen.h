#pragma once
#include <SFML/Graphics.hpp>
#include "Button.h"
#include "Battle.h"

class PostBattleScreen {
public:
    // Konstruktor przyjmuje rozmiar okna oraz wynik bitwy, aby dostosowaæ wyœwietlane informacje
    PostBattleScreen(float width, float height, Battle::BattleResult result);

    // G³ówna metoda uruchamiaj¹ca modalne okno post-bitwy,
    // które czeka na interakcjê u¿ytkownika (np. klikniêcie przycisku)
    void run();

private:
    // Obs³uga zdarzeñ okna (np. klikniêcia, zamkniêcia)
    void handleEvents();

    // Rysowanie elementów UI (tekst, przycisk itp.)
    void render();

    sf::RenderWindow window;          // Okno SFML do wyœwietlania ekranu po bitwie
    sf::Font font;                    // Czcionka do tekstu
    sf::Text resultText;              // Tekst informuj¹cy o wyniku bitwy (np. wygrana/przegrana)
    Button continueButton;            // Przycisk do kontynuacji gry po wyœwietleniu wyniku
    Battle::BattleResult battleResult; // Wynik bitwy przekazywany do klasy
};
