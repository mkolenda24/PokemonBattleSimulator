#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include "Button.h"
#include "AlertDialog.h"
#include <nlohmann/json.hpp>

// Klasa reprezentuj¹ca ekran logowania u¿ytkownika
class LoginScreen {
public:
    // Konstruktor - tworzy okno, ³aduje fonty itp.
    LoginScreen();

    // Uruchamia okno logowania i zwraca nazwê u¿ytkownika po sukcesie
    // Zwraca pusty string, gdy u¿ytkownik zamknie okno lub nie uda siê zalogowaæ
    std::string run();

private:
    // Informuje, które pole jest aktualnie aktywne (do wpisywania tekstu)
    enum class ActiveField { Username, Password };

    // Obs³uga zdarzeñ okna (klawiatura, mysz)
    void handleEvents();

    // Rysowanie elementów na ekranie
    void render();

    // Przetwarzanie znaków wprowadzanych z klawiatury (tekst)
    void processTextInput(sf::Uint32 unicode);

    // Obs³uga klawisza backspace
    void processBackspace();

    // Próba zalogowania siê (sprawdzenie poprawnoœci loginu i has³a)
    bool attemptLogin();

    sf::RenderWindow window;  // Okno SFML
    sf::Font font;            // Czcionka

    sf::Text userLabel, passLabel;       // Etykiety "Username" i "Password"
    sf::Text userText, passTextMasked;   // Teksty wpisywane (has³o maskowane)
    sf::RectangleShape userBox, passBox; // Ramki wokó³ pól tekstowych

    Button loginButton;                   // Przycisk "Login"
    Button backButton;                    // Przycisk "Back"
    AlertDialog alertDialog;              // Okno dialogowe do wyœwietlania alertów

    std::string username_input;           // Tekst wpisany w polu loginu
    std::string password_input;           // Tekst wpisany w polu has³a (ukrywany)

    ActiveField activeField = ActiveField::Username; // Aktualnie edytowane pole
    bool loginSuccess = false;                         // Flaga sukcesu logowania

    sf::Clock cursorClock;      // Zegar do migaj¹cego kursora
    bool showCursor = true;     // Flaga do pokazywania/ukrywania kursora
};
