#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include <iostream>
#include "Button.h"

// Klasa reprezentuj¹ca g³ówne menu aplikacji
class MainMenu {
public:
    // Definicja akcji, które mo¿na wybraæ w menu
    enum class MenuAction { None, NewTeam, LoadTeam, Logout, Exit };

    // Konstruktor menu przyjmuj¹cy rozmiar okna i nazwê u¿ytkownika (do powitania)
    MainMenu(float width, float height, const std::string& username);

    // Przesuniêcie zaznaczenia w menu w górê
    void moveUp();

    // Przesuniêcie zaznaczenia w menu w dó³
    void moveDown();

    // Obs³uga zdarzenia (np. klikniêcie, naciœniêcie klawisza), zwraca wybran¹ akcjê
    MenuAction handleEvent(sf::Event& event);

    // Aktualizacja stanu menu (np. animacje, odœwie¿anie)
    void update();

    // Rysowanie menu na podanym oknie renderowania
    void draw(sf::RenderWindow& targetWindow);

private:
    // Indeks aktualnie wybranej opcji w menu (size_t zamiast int dla bezpieczeñstwa typów)
    size_t selectedOptionIndex;

    sf::Font fontOption;  // Czcionka u¿ywana dla opcji menu
    sf::Font fontTitle;   // Czcionka u¿ywana dla tytu³u menu
    sf::Text title;       // Tekst tytu³u menu
    sf::Text welcomeText; // Tekst powitalny z nazw¹ u¿ytkownika
    std::vector<Button> menuButtons; // Wektor przycisków reprezentuj¹cych opcje menu

    sf::Texture backgroundTexture; // Tekstura t³a menu
    sf::Sprite backgroundSprite;   // Sprite t³a menu (wyœwietlany na ekranie)
};
