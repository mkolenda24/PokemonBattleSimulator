// Plik: RegistrationScreen.h
#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include "Button.h"
#include "AlertDialog.h"
#include <nlohmann/json.hpp>

class RegistrationScreen {
public:
    RegistrationScreen();

    // Uruchamia okno rejestracji i zwraca nazwê u¿ytkownika po udanej rejestracji.
    // Jeœli rejestracja siê nie powiod³a lub u¿ytkownik wyszed³, zwraca pusty string.
    std::string run();

private:
    // WskaŸnik na aktywne pole tekstowe (do wpisywania)
    enum class ActiveField { Username, Password, ConfirmPassword };

    // Obs³uga zdarzeñ (klawiatura, mysz)
    void handleEvents();

    // Rysowanie elementów interfejsu
    void render();

    // Przetwarzanie wprowadzonego znaku (unicode)
    void processTextInput(sf::Uint32 unicode);

    // Obs³uga usuwania znaku (Backspace)
    void processBackspace();

    // Próba rejestracji - sprawdzenie poprawnoœci danych i ewentualne wys³anie JSON itp.
    bool attemptRegistration();

    // Walidacja nazwy u¿ytkownika (np. d³ugoœæ, dozwolone znaki)
    bool validateUsername(const std::string& username);

    // Okno rejestracji
    sf::RenderWindow window;

    // Czcionka u¿ywana w UI
    sf::Font font;

    // Etykiety dla pól tekstowych
    sf::Text userLabel, passLabel, confirmPassLabel;

    // Teksty wyœwietlane w polach (maskowane lub nie)
    sf::Text userText, passTextMasked, confirmPassTextMasked;

    // Prostok¹ty reprezentuj¹ce pola tekstowe (podœwietlenie itp.)
    sf::RectangleShape userBox, passBox, confirmPassBox;

    // Przycisk rejestracji i przycisk powrotu
    Button registerButton;
    Button backButton;

    // Okno dialogowe do wyœwietlania alertów/komunikatów o b³êdach
    AlertDialog alertDialog;

    // Dane wprowadzone przez u¿ytkownika
    std::string username_input;
    std::string password_input;
    std::string confirm_password_input;

    // Które pole jest aktualnie aktywne (wpisywane)
    ActiveField activeField = ActiveField::Username;

    // Flaga wskazuj¹ca powodzenie rejestracji
    bool registrationSuccess = false;

    // Zegar do animacji migaj¹cego kursora
    sf::Clock cursorClock;

    // Czy aktualnie wyœwietlaæ kursor
    bool showCursor = true;
};
