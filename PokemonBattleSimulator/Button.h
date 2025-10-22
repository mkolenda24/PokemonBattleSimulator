#pragma once

#include <SFML/Graphics.hpp>
#include <string>

class Button {
public:
    // --- Konstruktor domyœlny ---
    Button();

    // --- Konstruktor z parametrami ---
    Button(const sf::Vector2f& size,
        const sf::Vector2f& position,
        const std::string& text,
        sf::Font& font,
        unsigned int charSize = 20);

    // --- Ustawienia kolorów i wygl¹du ---
    void setFillColor(const sf::Color& color);
    void setOutlineColor(const sf::Color& color);
    void setOutlineThickness(float thickness);
    void setTextColor(const sf::Color& color);
    void setText(const std::string& text);
    void setBackgroundColor(const sf::Color& color);

    // --- Pobierz aktualny kolor wype³nienia ---
    sf::Color getFillColor() const { return box.getFillColor(); }

    // --- Rysowanie przycisku ---
    void draw(sf::RenderWindow& window) const;

    // --- Sprawdzenie, czy kursor znajduje siê nad przyciskiem ---
    bool isMouseOver(const sf::Vector2f& mousePos) const;

private:
    sf::RectangleShape box;  // Prostok¹t reprezentuj¹cy t³o przycisku
    sf::Text label;          // Tekst wyœwietlany na przycisku
};
