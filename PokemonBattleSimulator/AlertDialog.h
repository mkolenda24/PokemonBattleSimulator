#pragma once

#include <SFML/Graphics.hpp>
#include <string>
#include "Button.h" 

// Klasa reprezentuj¹ca proste modalne okno typu "Yes/No"
class AlertDialog {
public:
    AlertDialog();
    AlertDialog(float width, float height, const std::string& fontPath = "Fonts/pokemon_classic.ttf");

    // Uruchamia okno dialogowe i czeka na wybór u¿ytkownika.
    // Zwraca true, jeœli u¿ytkownik kliknie "Yes", false w przeciwnym razie.
    bool runModal(const std::string& message, const std::string& title = "Alert",
        const std::string& yesText = "Yes", const std::string& noText = "No");

    // Sprawdza, czy okno jest aktualnie widoczne
    bool isVisible() const;

    // Zwraca ostatni stan wyboru u¿ytkownika (true = Yes)
    bool wasConfirmed() const;

private:
    // Pomocnicze metody do obs³ugi okna dialogowego
    void openWindow(const std::string& title);
    void setupElements(const std::string& message, const std::string& yesText, const std::string& noText);
    void closeWindow();
    void processEventsInModalLoop();
    void renderModalLoop();

    sf::Font font;
    sf::RenderWindow window;
    sf::RectangleShape box;
    sf::Text messageText;
    Button yesButton;
    Button noButton;

    int selectedButton = 0;       // 0 = Yes, 1 = No
    bool confirmedState = false;  // true, jeœli u¿ytkownik potwierdzi³

    float dialogWidth;
    float dialogHeight;
};
