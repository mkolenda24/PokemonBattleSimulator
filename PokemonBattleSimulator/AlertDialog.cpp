#include "AlertDialog.h"
#include <iostream> // Do komunikatów b³êdów

// Konstruktor domyœlny z ustalonymi rozmiarami i œcie¿k¹ do czcionki
AlertDialog::AlertDialog()
    : dialogWidth(550.f), dialogHeight(200.f),
    selectedButton(0), confirmedState(false) {
    if (!font.loadFromFile("Fonts/pokemon_classic.ttf")) {
        std::cerr << "Error: Could not load default font 'Fonts/pokemon_classic.ttf' in AlertDialog!" << std::endl;
    }
}

// Konstruktor z parametrami rozmiaru i œcie¿ki do czcionki
AlertDialog::AlertDialog(float width, float height, const std::string& fontPath)
    : dialogWidth(width), dialogHeight(height),
    selectedButton(0), confirmedState(false) {
    if (!font.loadFromFile(fontPath)) {
        std::cerr << "Error: Could not load font '" << fontPath << "' in AlertDialog!" << std::endl;
        // Próba za³adowania domyœlnej czcionki w razie niepowodzenia
        if (!font.loadFromFile("Fonts/pokemon_classic.ttf")) {
            std::cerr << "Critical Error: Could not load any font for AlertDialog!" << std::endl;
        }
    }
}

// Tworzy i otwiera okno dialogowe
void AlertDialog::openWindow(const std::string& title) {
    if (window.isOpen()) {
        window.close();
    }
    window.create(sf::VideoMode(static_cast<unsigned int>(dialogWidth), static_cast<unsigned int>(dialogHeight)),
        title, sf::Style::Titlebar | sf::Style::Close);
    window.setFramerateLimit(60);
    window.requestFocus();
}

// Ustawia t³o, tekst i pozycje przycisków
void AlertDialog::setupElements(const std::string& message, const std::string& yesText, const std::string& noText) {
    box.setSize({ dialogWidth, dialogHeight });
    box.setFillColor(sf::Color(50, 50, 50));
    box.setOutlineColor(sf::Color::White);
    box.setOutlineThickness(2.f);
    box.setPosition(0.f, 0.f);

    messageText.setFont(font);
    messageText.setString(message);
    messageText.setCharacterSize(20);
    messageText.setFillColor(sf::Color::White);

    // Wyœrodkowanie tekstu
    sf::FloatRect textBounds = messageText.getLocalBounds();
    messageText.setOrigin(textBounds.left + textBounds.width / 2.f, textBounds.top + textBounds.height / 2.f);
    messageText.setPosition(dialogWidth / 2.f, dialogHeight / 3.f);

    // Inicjalizacja przycisków
    yesButton = Button(
        { 120.f, 40.f },
        { dialogWidth / 2.f - 120.f - 10.f, dialogHeight - 70.f },
        yesText, font, 20
    );
    noButton = Button(
        { 120.f, 40.f },
        { dialogWidth / 2.f + 10.f, dialogHeight - 70.f },
        noText, font, 20
    );

    selectedButton = 0;
    confirmedState = false;
}

// Zamyka okno dialogowe
void AlertDialog::closeWindow() {
    if (window.isOpen()) {
        window.close();
    }
}

// Obs³uguje zdarzenia klawiatury i myszy w pêtli modalnej
void AlertDialog::processEventsInModalLoop() {
    if (!window.isOpen()) return;

    sf::Event event;
    while (window.pollEvent(event)) {
        if (event.type == sf::Event::Closed) {
            confirmedState = false;
            closeWindow();
            return;
        }

        if (event.type == sf::Event::KeyPressed) {
            if (event.key.code == sf::Keyboard::Left || event.key.code == sf::Keyboard::A) {
                selectedButton = 0;
            }
            else if (event.key.code == sf::Keyboard::Right || event.key.code == sf::Keyboard::D) {
                selectedButton = 1;
            }
            else if (event.key.code == sf::Keyboard::Enter || event.key.code == sf::Keyboard::Space) {
                confirmedState = (selectedButton == 0);
                closeWindow();
                return;
            }
            else if (event.key.code == sf::Keyboard::Escape) {
                confirmedState = false;
                closeWindow();
                return;
            }
        }

        if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
            sf::Vector2f mousePos = window.mapPixelToCoords({ event.mouseButton.x, event.mouseButton.y });
            if (yesButton.isMouseOver(mousePos)) {
                confirmedState = true;
                closeWindow();
                return;
            }
            else if (noButton.isMouseOver(mousePos)) {
                confirmedState = false;
                closeWindow();
                return;
            }
        }
    }
}

// Rysuje okno dialogowe i jego elementy
void AlertDialog::renderModalLoop() {
    if (!window.isOpen()) return;

    window.clear(sf::Color(30, 30, 30));

    // Ustawianie kolorów przycisków w zale¿noœci od wyboru
    yesButton.setFillColor(selectedButton == 0 ? sf::Color(0, 150, 0) : sf::Color(80, 80, 80));
    yesButton.setOutlineColor(selectedButton == 0 ? sf::Color::White : sf::Color(150, 150, 150));

    noButton.setFillColor(selectedButton == 1 ? sf::Color(150, 0, 0) : sf::Color(80, 80, 80));
    noButton.setOutlineColor(selectedButton == 1 ? sf::Color::White : sf::Color(150, 150, 150));

    // Rysowanie wszystkich elementów
    window.draw(box);
    window.draw(messageText);
    yesButton.draw(window);
    noButton.draw(window);

    window.display();
}

// Uruchamia pêtlê modaln¹ a¿ do zamkniêcia okna
bool AlertDialog::runModal(const std::string& message, const std::string& title,
    const std::string& yesText, const std::string& noText) {
    openWindow(title);
    setupElements(message, yesText, noText);

    while (window.isOpen()) {
        processEventsInModalLoop();
        renderModalLoop();
    }

    return confirmedState;
}

// Sprawdza, czy okno dialogowe jest otwarte
bool AlertDialog::isVisible() const {
    return window.isOpen();
}

// Zwraca wynik ostatniego potwierdzenia
bool AlertDialog::wasConfirmed() const {
    return confirmedState;
}
