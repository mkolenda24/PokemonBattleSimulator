#include "LoginScreen.h"
#include <iostream>
#include <fstream>

using json = nlohmann::json;

// Konstruktor klasy LoginScreen - tworzy okno logowania i ustawia wszystkie elementy GUI
LoginScreen::LoginScreen() {
    // Utworzenie okna SFML o rozmiarze 600x400 pikseli z tytu³em "Login"
    window.create(sf::VideoMode(600, 400), "Login", sf::Style::Titlebar | sf::Style::Close);
    window.setFramerateLimit(60); // Limit FPS, aby unikn¹æ zbyt szybkiego odœwie¿ania

    // £adowanie czcionki do wyœwietlania tekstu, wypisanie b³êdu w przypadku niepowodzenia
    if (!font.loadFromFile("Fonts/pokemon_classic.ttf")) {
        std::cerr << "Error: Could not load font for LoginScreen!" << std::endl;
    }

    // Ustawienia etykiety "Username:"
    userLabel.setFont(font);
    userLabel.setString("Username:");
    userLabel.setCharacterSize(24);
    userLabel.setPosition(50, 50);

    // Ustawienia etykiety "Password:"
    passLabel.setFont(font);
    passLabel.setString("Password:");
    passLabel.setCharacterSize(24);
    passLabel.setPosition(50, 150);

    // Pole tekstowe do wpisania nazwy u¿ytkownika (prostok¹t)
    userBox.setSize({ 500, 40 });
    userBox.setPosition({ 50, 85 });
    userBox.setFillColor(sf::Color(80, 80, 80)); // ciemnoszare t³o pola
    userBox.setOutlineThickness(2.f);            // gruboœæ ramki (kolor ramki ustawiany dynamicznie w renderze)

    // Pole tekstowe do wpisania has³a (prostok¹t)
    passBox.setSize({ 500, 40 });
    passBox.setPosition({ 50, 185 });
    passBox.setFillColor(sf::Color(80, 80, 80));
    passBox.setOutlineThickness(2.f);

    // Tekst wyœwietlaj¹cy wpisany login
    userText.setFont(font);
    userText.setCharacterSize(22);
    userText.setFillColor(sf::Color::White);
    userText.setPosition(60, 90);

    // Tekst wyœwietlaj¹cy has³o jako gwiazdki (maskowane)
    passTextMasked.setFont(font);
    passTextMasked.setCharacterSize(30); // wiêksze gwiazdki dla lepszej widocznoœci
    passTextMasked.setFillColor(sf::Color::White);
    passTextMasked.setPosition(60, 185);

    // Przycisk "Login" z ustawion¹ pozycj¹ i rozmiarem
    loginButton = Button(sf::Vector2f(200, 50), sf::Vector2f(350, 300), "Login", font, 28);

    // Przycisk "Back" do zamkniêcia okna lub powrotu
    backButton = Button(sf::Vector2f(200, 50), sf::Vector2f(50, 300), "Back", font, 28);
}

// G³ówna pêtla uruchamiaj¹ca ekran logowania, zwraca nazwê u¿ytkownika po udanym logowaniu
std::string LoginScreen::run() {
    while (window.isOpen()) {
        handleEvents(); // obs³uga zdarzeñ (klawiatura, mysz)
        render();       // rysowanie elementów GUI
    }
    // Jeœli zalogowano pomyœlnie, zwraca nazwê u¿ytkownika, w przeciwnym razie pusty string
    return loginSuccess ? username_input : "";
}

// Funkcja obs³uguj¹ca zdarzenia okna (klawiatura, mysz, zamkniêcie okna)
void LoginScreen::handleEvents() {
    sf::Event event;
    while (window.pollEvent(event)) {
        if (event.type == sf::Event::Closed) {
            window.close(); // zamkniêcie okna
        }

        if (event.type == sf::Event::MouseButtonPressed) {
            // Pozycja kursora myszy
            sf::Vector2f mousePos(static_cast<float>(event.mouseButton.x), static_cast<float>(event.mouseButton.y));

            // Ustaw aktywne pole tekstowe w zale¿noœci od klikniêcia na odpowiednie pole
            if (userBox.getGlobalBounds().contains(mousePos)) {
                activeField = ActiveField::Username;
            }
            else if (passBox.getGlobalBounds().contains(mousePos)) {
                activeField = ActiveField::Password;
            }
            // Klikniêcie przycisku "Login" - próba zalogowania
            else if (loginButton.isMouseOver(mousePos)) {
                if (attemptLogin()) {
                    window.close(); // zamkniêcie okna po udanym logowaniu
                }
            }
            // Klikniêcie przycisku "Back" - zamkniêcie okna bez logowania
            else if (backButton.isMouseOver(mousePos)) {
                window.close();
            }
        }

        if (event.type == sf::Event::KeyPressed) {
            // Prze³¹czanie aktywnego pola klawiszem Tab
            if (event.key.code == sf::Keyboard::Tab) {
                activeField = (activeField == ActiveField::Username) ? ActiveField::Password : ActiveField::Username;
            }
            // Usuwanie ostatniego znaku z aktywnego pola przy Backspace
            else if (event.key.code == sf::Keyboard::BackSpace) {
                processBackspace();
            }
            // Enter próbuje zalogowaæ u¿ytkownika
            else if (event.key.code == sf::Keyboard::Enter) {
                if (attemptLogin()) {
                    window.close();
                }
            }
        }

        // Obs³uga wprowadzania tekstu (wpisywanie znaków)
        if (event.type == sf::Event::TextEntered) {
            processTextInput(event.text.unicode);
        }
    }
}

// Dodaje wpisany znak do aktywnego pola tekstowego (username lub password)
void LoginScreen::processTextInput(sf::Uint32 unicode) {
    // Akceptuje tylko standardowe znaki ASCII oprócz backspace, enter i tab
    if (unicode < 128 && unicode != 8 && unicode != 13 && unicode != 9) {
        if (activeField == ActiveField::Username) {
            // Ograniczenie d³ugoœci loginu do 16 znaków
            if (username_input.length() < 16) username_input += static_cast<char>(unicode);
        }
        else {
            // Ograniczenie d³ugoœci has³a do 24 znaków
            if (password_input.length() < 24) password_input += static_cast<char>(unicode);
        }
    }
}

// Usuwa ostatni znak z aktywnego pola tekstowego (Backspace)
void LoginScreen::processBackspace() {
    if (activeField == ActiveField::Username) {
        if (!username_input.empty()) username_input.pop_back();
    }
    else {
        if (!password_input.empty()) password_input.pop_back();
    }
}

// Próba zalogowania siê na podstawie danych w pliku JSON u¿ytkownika
bool LoginScreen::attemptLogin() {
    // Plik zapisu u¿ytkownika o nazwie loginu.json
    std::string saveFile = "saves/" + username_input + ".json";
    std::ifstream file(saveFile);

    // Jeœli plik nie istnieje, wyœwietl alert "User not found!"
    if (!file.is_open()) {
        alertDialog.runModal("User not found!", "Login Error", "OK", "EXIT");
        return false;
    }

    try {
        // Parsowanie pliku JSON
        json data = json::parse(file);
        std::string storedPassword = data["password"];

        // Porównanie wpisanego has³a z tym zapisanym
        if (password_input == storedPassword) {
            loginSuccess = true;
            return true;
        }
        else {
            // Has³o niepoprawne - wyœwietlenie alertu
            alertDialog.runModal("Invalid password!", "Login Error", "OK", "EXIT");
            return false;
        }
    }
    catch (json::exception& e) {
        // B³¹d parsowania JSON (np. uszkodzony plik) - wyœwietlenie alertu
        alertDialog.runModal("Save file is corrupted!", "Login Error", "OK", "EXIT");
        std::cerr << "JSON parse error during login: " << e.what() << std::endl;
        return false;
    }
}

// Rysowanie elementów GUI na ekranie
void LoginScreen::render() {
    // Kolor obramowania aktywnego pola na ¿ó³to, pozosta³ych na bia³o
    userBox.setOutlineColor(activeField == ActiveField::Username ? sf::Color::Yellow : sf::Color::White);
    passBox.setOutlineColor(activeField == ActiveField::Password ? sf::Color::Yellow : sf::Color::White);

    // Ustawienie tekstów wyœwietlanych w polach
    userText.setString(username_input);
    // Has³o jest maskowane gwiazdkami
    passTextMasked.setString(std::string(password_input.length(), '*'));

    window.clear(sf::Color(20, 20, 80)); // Ciemne t³o

    // Rysowanie wszystkich elementów na ekranie
    window.draw(userLabel);
    window.draw(userBox);
    window.draw(userText);
    window.draw(passLabel);
    window.draw(passBox);
    window.draw(passTextMasked);
    loginButton.draw(window);
    backButton.draw(window);

    // Migaj¹cy kursor w aktywnym polu (zmienia widocznoœæ co 0.5 sekundy)
    if (cursorClock.getElapsedTime().asSeconds() > 0.5f) {
        showCursor = !showCursor;
        cursorClock.restart();
    }
    if (showCursor) {
        sf::Text cursor("_", font, 22);
        if (activeField == ActiveField::Username) {
            cursor.setPosition(userText.getPosition().x + userText.getGlobalBounds().width + 2, userText.getPosition().y);
        }
        else {
            // Wysokoœæ kursora dostosowana do wiêkszej czcionki w polu has³a
            cursor.setPosition(passTextMasked.getPosition().x + passTextMasked.getGlobalBounds().width + 2, passTextMasked.getPosition().y - 5);
        }
        window.draw(cursor);
    }

    // Wyœwietlenie wyrenderowanych elementów na ekranie
    window.display();
}
