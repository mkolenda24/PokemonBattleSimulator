#include "RegistrationScreen.h"
#include <iostream>
#include <fstream>
#include <filesystem>
#include <regex> 
#include <cctype>

using json = nlohmann::json;

// Konstruktor ustawiaj¹cy okno i inicjalizuj¹cy elementy GUI
RegistrationScreen::RegistrationScreen() {
    window.create(sf::VideoMode(600, 500), "Register", sf::Style::Titlebar | sf::Style::Close);
    window.setFramerateLimit(60);

    // Za³aduj font
    if (!font.loadFromFile("Fonts/pokemon_classic.ttf")) {
        std::cerr << "Error: Could not load font for RegistrationScreen!" << std::endl;
    }

    // Ustawienia etykiet pól tekstowych
    userLabel.setFont(font);
    userLabel.setString("Username:");
    userLabel.setCharacterSize(24);
    userLabel.setPosition(50, 50);

    passLabel.setFont(font);
    passLabel.setString("Password:");
    passLabel.setCharacterSize(24);
    passLabel.setPosition(50, 150);

    confirmPassLabel.setFont(font);
    confirmPassLabel.setString("Confirm Password:");
    confirmPassLabel.setCharacterSize(24);
    confirmPassLabel.setPosition(50, 250);

    // Ustawienia prostok¹tów pól tekstowych (input box)
    userBox.setSize({ 500, 40 });
    userBox.setPosition({ 50, 85 });
    userBox.setFillColor(sf::Color(80, 80, 80));
    userBox.setOutlineThickness(2.f);

    passBox.setSize({ 500, 40 });
    passBox.setPosition({ 50, 185 });
    passBox.setFillColor(sf::Color(80, 80, 80));
    passBox.setOutlineThickness(2.f);

    confirmPassBox.setSize({ 500, 40 });
    confirmPassBox.setPosition({ 50, 285 });
    confirmPassBox.setFillColor(sf::Color(80, 80, 80));
    confirmPassBox.setOutlineThickness(2.f);

    // Teksty wyœwietlaj¹ce zawartoœæ pól (tekst wprowadzony przez u¿ytkownika)
    userText.setFont(font);
    userText.setCharacterSize(22);
    userText.setFillColor(sf::Color::White);
    userText.setPosition(60, 90);

    passTextMasked.setFont(font);
    passTextMasked.setCharacterSize(30);
    passTextMasked.setFillColor(sf::Color::White);
    passTextMasked.setPosition(60, 185);

    confirmPassTextMasked.setFont(font);
    confirmPassTextMasked.setCharacterSize(30);
    confirmPassTextMasked.setFillColor(sf::Color::White);
    confirmPassTextMasked.setPosition(60, 285);

    // Przyciski rejestracji i powrotu
    registerButton = Button(sf::Vector2f(200, 50), sf::Vector2f(350, 400), "Register", font, 28);
    backButton = Button(sf::Vector2f(200, 50), sf::Vector2f(50, 400), "Back", font, 28);
}

// G³ówna pêtla okna, uruchamia obs³ugê zdarzeñ i renderowanie
std::string RegistrationScreen::run() {
    while (window.isOpen()) {
        handleEvents();
        render();
    }
    // Zwraca nazwê u¿ytkownika jeœli rejestracja siê powiod³a, inaczej pusty string
    return registrationSuccess ? username_input : "";
}

// Obs³uga zdarzeñ okna (mysz, klawiatura)
void RegistrationScreen::handleEvents() {
    sf::Event event;
    while (window.pollEvent(event)) {
        // Zamkniêcie okna
        if (event.type == sf::Event::Closed) {
            window.close();
        }

        // Obs³uga klikniêæ myszy
        if (event.type == sf::Event::MouseButtonPressed) {
            sf::Vector2f mousePos(static_cast<float>(event.mouseButton.x), static_cast<float>(event.mouseButton.y));

            // Ustaw aktywne pole tekstowe na podstawie klikniêcia
            if (userBox.getGlobalBounds().contains(mousePos)) activeField = ActiveField::Username;
            else if (passBox.getGlobalBounds().contains(mousePos)) activeField = ActiveField::Password;
            else if (confirmPassBox.getGlobalBounds().contains(mousePos)) activeField = ActiveField::ConfirmPassword;

            // Obs³uga klikniêcia przycisku rejestracji
            else if (registerButton.isMouseOver(mousePos)) {
                if (attemptRegistration()) window.close();
            }
            // Obs³uga klikniêcia przycisku powrotu
            else if (backButton.isMouseOver(mousePos)) {
                window.close();
            }
        }

        // Obs³uga klawiatury
        if (event.type == sf::Event::KeyPressed) {
            // Prze³¹czanie aktywnego pola tekstowego klawiszem TAB
            if (event.key.code == sf::Keyboard::Tab) {
                if (activeField == ActiveField::Username) activeField = ActiveField::Password;
                else if (activeField == ActiveField::Password) activeField = ActiveField::ConfirmPassword;
                else activeField = ActiveField::Username;
            }
            // Usuwanie znaku (backspace)
            else if (event.key.code == sf::Keyboard::BackSpace) {
                processBackspace();
            }
            // Próba rejestracji po naciœniêciu Enter
            else if (event.key.code == sf::Keyboard::Enter) {
                if (attemptRegistration()) window.close();
            }
        }

        // Obs³uga wpisywania tekstu (znaki Unicode)
        if (event.type == sf::Event::TextEntered) {
            processTextInput(event.text.unicode);
        }
    }
}

// Dodawanie znaków do aktywnego pola tekstowego
void RegistrationScreen::processTextInput(sf::Uint32 unicode) {
    // Ignoruj specjalne znaki (backspace, enter, tab)
    if (unicode < 128 && unicode != 8 && unicode != 13 && unicode != 9) {
        if (activeField == ActiveField::Username) {
            if (username_input.length() < 16) username_input += static_cast<char>(unicode);
        }
        else if (activeField == ActiveField::Password) {
            if (password_input.length() < 24) password_input += static_cast<char>(unicode);
        }
        else {
            if (confirm_password_input.length() < 24) confirm_password_input += static_cast<char>(unicode);
        }
    }
}

// Usuwanie ostatniego znaku w aktywnym polu tekstowym (backspace)
void RegistrationScreen::processBackspace() {
    if (activeField == ActiveField::Username) {
        if (!username_input.empty()) username_input.pop_back();
    }
    else if (activeField == ActiveField::Password) {
        if (!password_input.empty()) password_input.pop_back();
    }
    else {
        if (!confirm_password_input.empty()) confirm_password_input.pop_back();
    }
}

// Próba zarejestrowania u¿ytkownika po wciœniêciu przycisku lub Enter
bool RegistrationScreen::attemptRegistration() {
    // Walidacja nazwy u¿ytkownika
    if (!validateUsername(username_input)) {
        alertDialog.runModal("Invalid username!\n(3-16 chars, letters, numbers, _)", "Registration Error", "OK", "EXIT");
        return false;
    }

    // SprawdŸ, czy u¿ytkownik ju¿ istnieje (plik JSON)
    if (std::filesystem::exists("saves/" + username_input + ".json")) {
        alertDialog.runModal("User already exists!", "Registration Error", "OK", "EXIT");
        return false;
    }

    // Sprawdzenie d³ugoœci has³a
    if (password_input.length() < 6) {
        alertDialog.runModal("Password must be at least 6 characters long!", "Registration Error", "OK", "EXIT");
        return false;
    }

    // Sprawdzenie czy has³a siê zgadzaj¹
    if (password_input != confirm_password_input) {
        alertDialog.runModal("Passwords do not match!", "Registration Error", "OK", "EXIT");
        return false;
    }

    // Tworzenie obiektu JSON z danymi u¿ytkownika
    json data;
    data["username"] = username_input;
    data["password"] = password_input;
    data["savedTeams"] = json::array();

    // Zapis danych do pliku
    std::ofstream file("saves/" + username_input + ".json");
    file << data.dump(4);
    file.close();

    // Komunikat sukcesu
    alertDialog.runModal("Account created successfully!", "Success", "OK", "EXIT");
    registrationSuccess = true;
    return true;
}

// Walidacja nazwy u¿ytkownika za pomoc¹ wyra¿enia regularnego
bool RegistrationScreen::validateUsername(const std::string& username) {
    // Regex pozwala na litery, cyfry i podkreœlnik, d³ugoœæ 3-16 znaków
    const std::regex pattern("^[a-zA-Z0-9_]{3,16}$");

    // SprawdŸ, czy ca³y string pasuje do wzorca
    return std::regex_match(username, pattern);
}

// Renderowanie GUI
void RegistrationScreen::render() {
    // Podœwietlenie aktywnego pola na ¿ó³to, pozosta³ych na bia³o
    userBox.setOutlineColor(activeField == ActiveField::Username ? sf::Color::Yellow : sf::Color::White);
    passBox.setOutlineColor(activeField == ActiveField::Password ? sf::Color::Yellow : sf::Color::White);
    confirmPassBox.setOutlineColor(activeField == ActiveField::ConfirmPassword ? sf::Color::Yellow : sf::Color::White);

    // Ustawianie tekstu w polach (has³a maskowane gwiazdkami)
    userText.setString(username_input);
    passTextMasked.setString(std::string(password_input.length(), '*'));
    confirmPassTextMasked.setString(std::string(confirm_password_input.length(), '*'));

    window.clear(sf::Color(20, 20, 80)); // Wyczyœæ okno t³em
    // Rysuj elementy GUI
    window.draw(userLabel);
    window.draw(userBox);
    window.draw(userText);
    window.draw(passLabel);
    window.draw(passBox);
    window.draw(passTextMasked);
    window.draw(confirmPassLabel);
    window.draw(confirmPassBox);
    window.draw(confirmPassTextMasked);
    registerButton.draw(window);
    backButton.draw(window);

    // Migaj¹cy kursor dla aktywnego pola
    sf::Text cursor("_", font, 22);
    if (showCursor) {
        if (activeField == ActiveField::Username) {
            cursor.setPosition(userText.getPosition().x + userText.getGlobalBounds().width + 2, userText.getPosition().y);
        }
        else if (activeField == ActiveField::Password) {
            cursor.setPosition(passTextMasked.getPosition().x + passTextMasked.getGlobalBounds().width + 2, passTextMasked.getPosition().y - 5);
        }
        else {
            cursor.setPosition(confirmPassTextMasked.getPosition().x + confirmPassTextMasked.getGlobalBounds().width + 2, confirmPassTextMasked.getPosition().y - 5);
        }
        window.draw(cursor);
    }
    // Prze³¹cz miganie kursora co 0.5 sekundy
    if (cursorClock.getElapsedTime().asSeconds() > 0.5f) {
        showCursor = !showCursor;
        cursorClock.restart();
    }

    window.display(); // Wyœwietl ca³¹ zawartoœæ
}
