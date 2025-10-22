#include "Button.h"

// --- Konstruktor domyœlny ---
Button::Button()
{
}

// --- Konstruktor ustawiaj¹cy rozmiar, pozycjê, tekst i font ---
Button::Button(const sf::Vector2f& size, const sf::Vector2f& position, const std::string& text, sf::Font& font, unsigned int charSize) {
    box.setSize(size);
    box.setPosition(position);
    box.setFillColor(sf::Color(50, 50, 50));         // Domyœlny kolor t³a
    box.setOutlineColor(sf::Color::White);           // Kolor obrysu
    box.setOutlineThickness(2.f);                     // Gruboœæ obrysu

    label.setFont(font);
    label.setString(text);
    label.setCharacterSize(charSize);
    label.setFillColor(sf::Color::White);             // Kolor tekstu

    // Wyœrodkuj tekst wzglêdem prostok¹ta
    sf::FloatRect textBounds = label.getLocalBounds();
    label.setPosition(
        position.x + (size.x - textBounds.width) / 2.f,
        position.y + (size.y - textBounds.height) / 2.f - 5.f  // Korekta pionowa dla lepszego wyœrodkowania
    );
}

// --- Ustawia kolor wype³nienia przycisku ---
void Button::setFillColor(const sf::Color& color) {
    box.setFillColor(color);
}

// --- Ustawia kolor obrysu przycisku ---
void Button::setOutlineColor(const sf::Color& color) {
    box.setOutlineColor(color);
}

// --- Ustawia gruboœæ obrysu ---
void Button::setOutlineThickness(float thickness) {
    box.setOutlineThickness(thickness);
}

// --- Ustawia kolor tekstu ---
void Button::setTextColor(const sf::Color& color) {
    label.setFillColor(color);
}

// --- Ustawia tekst i wyœrodkowuje go ponownie ---
void Button::setText(const std::string& text) {
    label.setString(text);

    // Wyœrodkuj tekst po zmianie
    sf::FloatRect textBounds = label.getLocalBounds();
    sf::Vector2f position = box.getPosition();
    sf::Vector2f size = box.getSize();
    label.setPosition(
        position.x + (size.x - textBounds.width) / 2.f,
        position.y + (size.y - textBounds.height) / 2.f - 5.f
    );
}

// --- Rysuje przycisk (prostok¹t + tekst) ---
void Button::draw(sf::RenderWindow& window) const {
    window.draw(box);
    window.draw(label);
}

// --- Sprawdza, czy myszka jest nad przyciskiem ---
bool Button::isMouseOver(const sf::Vector2f& mousePos) const {
    return box.getGlobalBounds().contains(mousePos);
}

// --- Dodatkowa metoda do ustawiania t³a przycisku (alias setFillColor) ---
void Button::setBackgroundColor(const sf::Color& color) {
    box.setFillColor(color);
}
