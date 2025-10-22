#include "ProfileSelection.h"
#include <iostream>

ProfileSelection::ProfileSelection() {
    // Tworzymy okno modalne do wpisania nazwy profilu
    window.create(sf::VideoMode(600, 300), "Select Profile", sf::Style::Titlebar | sf::Style::Close);
    window.setFramerateLimit(60);

    // Wczytujemy czcionkê
    if (!font.loadFromFile("Fonts/pokemon_classic.ttf")) {
        std::cerr << "Error: Could not load font for ProfileSelection!" << std::endl;
    }

    // Ustawienia tekstu tytu³owego
    titleText.setFont(font);
    titleText.setString("Enter your name:");
    titleText.setCharacterSize(30);
    titleText.setPosition(50, 50);

    // Ustawienia tekstu wpisywanej nazwy
    inputText.setFont(font);
    inputText.setCharacterSize(28);
    inputText.setFillColor(sf::Color::Yellow);
    inputText.setPosition(50, 120);

    // Migaj¹cy kursor (podkreœlnik)
    cursor.setFont(font);
    cursor.setString("_");
    cursor.setCharacterSize(28);
    cursor.setFillColor(sf::Color::Yellow);

    // Przycisk potwierdzenia wyboru
    confirmButton = Button(sf::Vector2f(200, 50), sf::Vector2f(200, 200), "Confirm", font, 24);
}

std::string ProfileSelection::run() {
    // G³ówna pêtla okna modalnego - dzia³a do momentu zamkniêcia
    while (window.isOpen()) {
        handleEvents();  // Obs³uga zdarzeñ (klawiatura, mysz)
        render();        // Rysowanie interfejsu
    }
    // Zwracamy nazwê tylko jeœli zosta³a zatwierdzona, w przeciwnym wypadku pusty string
    return confirmed ? username_input : "";
}

void ProfileSelection::handleEvents() {
    sf::Event event;
    while (window.pollEvent(event)) {
        if (event.type == sf::Event::Closed) {
            window.close(); // Zamkniêcie okna
        }

        // Obs³uga wpisywania znaków (TextEntered)
        if (event.type == sf::Event::TextEntered) {
            // Przyjmujemy tylko ASCII (bez znaków specjalnych Enter i Backspace)
            if (event.text.unicode < 128 && event.text.unicode != 8 /*Backspace*/ && event.text.unicode != 13 /*Enter*/) {
                if (username_input.length() < 16) { // Maksymalna d³ugoœæ nazwy to 16 znaków
                    username_input += static_cast<char>(event.text.unicode);
                }
            }
        }

        // Obs³uga klawiszy specjalnych (Backspace, Enter)
        if (event.type == sf::Event::KeyPressed) {
            if (event.key.code == sf::Keyboard::BackSpace) {
                if (!username_input.empty()) {
                    username_input.pop_back(); // Usuwanie ostatniego znaku
                }
            }
            if (event.key.code == sf::Keyboard::Enter) {
                if (validateUsername(username_input)) { // Sprawdzenie poprawnoœci nazwy
                    confirmed = true;
                    window.close(); // Zamkniêcie okna po zatwierdzeniu
                }
            }
        }

        // Obs³uga klikniêcia przycisku "Confirm"
        if (event.type == sf::Event::MouseButtonPressed) {
            sf::Vector2f mousePos(static_cast<float>(event.mouseButton.x), static_cast<float>(event.mouseButton.y));
            if (confirmButton.isMouseOver(mousePos)) {
                if (validateUsername(username_input)) { // Walidacja przed zatwierdzeniem
                    confirmed = true;
                    window.close();
                }
            }
        }
    }
}

void ProfileSelection::render() {
    // Ustawiamy tekst wpisywany przez u¿ytkownika
    inputText.setString(username_input);

    // Ustawiamy pozycjê kursora zaraz po tekœcie
    sf::Vector2f textPos = inputText.getPosition();
    cursor.setPosition(textPos.x + inputText.getGlobalBounds().width + 5, textPos.y);

    // Miganie kursora co 0.5 sekundy
    if (cursorClock.getElapsedTime().asSeconds() > 0.5f) {
        showCursor = !showCursor;
        cursorClock.restart();
    }

    // Rysujemy interfejs
    window.clear(sf::Color(20, 20, 80)); // T³o - ciemny niebieski
    window.draw(titleText);
    window.draw(inputText);
    if (showCursor) window.draw(cursor);
    confirmButton.draw(window);
    window.display();
}

// Walidacja nazwy u¿ytkownika - d³ugoœæ i dozwolone znaki (litery, cyfry, podkreœlnik)
bool ProfileSelection::validateUsername(const std::string& username) {
    if (username.length() < 3 || username.length() > 16) {
        std::cout << "Validation failed: Username must be between 3 and 16 characters." << std::endl;
        return false;
    }

    auto is_valid_char = [](char c) {
        return std::isalnum(static_cast<unsigned char>(c)) || c == '_';
        };

    if (!std::ranges::all_of(username, is_valid_char)) {
        std::cout << "Validation failed: Username can only contain letters, numbers, and underscores." << std::endl;
        return false;
    }

    return true; // Wszystko OK
}
