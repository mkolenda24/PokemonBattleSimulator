#include "PostBattleScreen.h"
#include <iostream>

PostBattleScreen::PostBattleScreen(float width, float height, Battle::BattleResult result)
    : battleResult(result)
{
    // Tworzymy okno o sta³ych wymiarach 600x400, z paskiem tytu³u i przyciskiem zamykania
    window.create(sf::VideoMode(600, 400), "Battle Over", sf::Style::Titlebar | sf::Style::Close);
    window.setFramerateLimit(60);

    // £adujemy czcionkê, wypisujemy b³¹d jeœli siê nie uda
    if (!font.loadFromFile("Fonts/pokemon_classic.ttf")) {
        std::cerr << "Error: Could not load font in PostBattleScreen!\n";
    }

    // Konfigurujemy tekst wynikowy: czcionka, rozmiar
    resultText.setFont(font);
    resultText.setCharacterSize(60);

    // Ustawiamy tekst i kolor w zale¿noœci od wyniku bitwy
    if (battleResult == Battle::BattleResult::PlayerWon) {
        resultText.setString("You Won!");
        resultText.setFillColor(sf::Color::Cyan);
    }
    else {
        resultText.setString("You Lost!");
        resultText.setFillColor(sf::Color(255, 80, 80)); // Czerwony dla przegranej
    }

    // Wyœrodkowanie tekstu wzglêdem okna
    sf::FloatRect textRect = resultText.getLocalBounds();
    resultText.setOrigin(textRect.left + textRect.width / 2.0f, textRect.top + textRect.height / 2.0f);
    resultText.setPosition(window.getSize().x / 2.0f, window.getSize().y / 3.0f);

    // Inicjalizacja przycisku "Continue" pod tekstem
    continueButton = Button({ 250, 60 }, { 175, 250 }, "Continue", font, 30);
}

void PostBattleScreen::run() {
    // G³ówna pêtla okna: obs³uga zdarzeñ i renderowanie dopóki okno jest otwarte
    while (window.isOpen()) {
        handleEvents();
        render();
    }
}

void PostBattleScreen::handleEvents() {
    sf::Event event;
    while (window.pollEvent(event)) {
        // Zamkniêcie okna
        if (event.type == sf::Event::Closed) {
            window.close();
        }
        // Zamkniêcie okna przy Enterze
        if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Enter) {
            window.close();
        }
        // Klikniêcie przycisku "Continue"
        if (event.type == sf::Event::MouseButtonPressed) {
            if (continueButton.isMouseOver(window.mapPixelToCoords({ event.mouseButton.x, event.mouseButton.y }))) {
                window.close();
            }
        }
    }
}

void PostBattleScreen::render() {
    // Czyszczenie ekranu na ciemnoniebieski kolor
    window.clear(sf::Color(30, 30, 90));
    // Rysowanie tekstu wyniku
    window.draw(resultText);
    // Rysowanie przycisku "Continue"
    continueButton.draw(window);
    // Wyœwietlenie wszystkiego na ekran
    window.display();
}
