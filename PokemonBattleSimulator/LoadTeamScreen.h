#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include "Button.h"
#include <nlohmann/json.hpp>

class LoadTeamScreen {
public:
    // Konstruktor przyjmuje nazwê u¿ytkownika, aby wiedzieæ, z którego pliku odczytaæ dru¿yny
    LoadTeamScreen(const std::string& username);

    // NOWA funkcja usuwaj¹ca dru¿ynê z listy zapisów na podstawie indeksu
    void deleteTeamAtIndex(size_t index);

    // Uruchamia g³ówn¹ pêtlê ekranu i zwraca nazwy Pokemonów z wybranej dru¿yny
    std::vector<std::string> run();

private:
    // Prosta struktura reprezentuj¹ca jedn¹ zapisan¹ dru¿ynê
    struct SavedTeam {
        std::string teamName;               // Nazwa dru¿yny
        std::vector<std::string> pokemonNames; // Lista nazw Pokemonów w dru¿ynie
    };

    // Obs³uguje zdarzenia okna (np. klikniêcia przycisków)
    void handleEvents();

    // Rysuje elementy ekranu
    void render();

    // Wczytuje listê zapisanych dru¿yn z pliku JSON na podstawie nazwy u¿ytkownika
    void loadTeamsFromFile();

    sf::RenderWindow window;               // Okno SFML
    sf::Font font;                        // Czcionka do tekstów
    sf::Text titleText;                   // Tekst tytu³owy ekranu

    std::vector<Button> teamButtons;      // Przyciski reprezentuj¹ce ka¿d¹ zapisan¹ dru¿ynê
    Button backButton;                    // Przycisk powrotu do poprzedniego menu

    std::string username;                 // Nazwa aktualnie zalogowanego u¿ytkownika
    std::vector<SavedTeam> savedTeamsData; // Dane wszystkich wczytanych dru¿yn u¿ytkownika

    std::vector<Button> deleteButtons;    // NOWY wektor przycisków "Delete" do usuwania dru¿yn

    std::vector<std::string> selectedTeamPokemonNames; // Nazwy Pokemonów z dru¿yny wybranej przez gracza

    bool selectionMade = false;            // Flaga oznaczaj¹ca, ¿e gracz wybra³ ju¿ dru¿ynê i mo¿na zakoñczyæ dzia³anie ekranu
};
