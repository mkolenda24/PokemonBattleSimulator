#pragma once
#include <SFML/Graphics.hpp>
#include <stack>
#include <iostream>
#include <vector>
#include "PokemonSlotRow.h"
#include "Button.h"
#include "Pokemon.h"
#include "AlertDialog.h"

class TeamSelection {
public:
    // Mo¿liwe wyniki akcji w ekranie wyboru dru¿yny
    enum class Result { None, Play, Exit, Remove };

    // Konstruktor z ustawieniem rozmiaru okna, dostêpnych Pokemonów oraz nazwy u¿ytkownika
    TeamSelection(unsigned int width, unsigned int height, const std::vector<Pokemon>& allPokemons, const std::string& username);

    // Obs³uga zdarzeñ (np. klikniêcia, klawiatura)
    Result handleEvent(sf::Event& event);

    // Aktualizacja logiki ekranu (np. animacje, zmiany stanu)
    void update();

    // Rysowanie elementów na oknie
    void draw(sf::RenderWindow& targetWindow);

    // Pobranie wybranej dru¿yny Pokemonów
    std::vector<Pokemon> getSelectedTeam() const;

private:
    // Obs³uga wyboru Pokemona z siatki
    void handlePokemonSelection();

    // Obs³uga usuwania Pokemona z dru¿yny
    void handlePokemonRemoval();

    // Obs³uga zapisu dru¿yny do pliku lub stanu
    void handleSaveTeam();

    PokemonSlotRow slotRow;                     // Pasek pokazuj¹cy wybrane sloty dru¿yny
    std::vector<sf::Sprite> selectionGrid;     // Siatka sprite'ów dostêpnych Pokemonów
    sf::Font font;                             // Font do rysowania tekstów

    int selectedGridIndex;                     // Indeks aktualnie wybranego elementu w siatce
    sf::RectangleShape highlightRect;         // Prostok¹t podœwietlaj¹cy wybran¹ komórkê

    bool teamSlotFilled[6] = { false };       // Tablica statusów slotów dru¿yny (czy zajêty)
    std::vector<int> teamSlotPokemonIndices;  // Indeksy Pokemonów przypisanych do slotów dru¿yny
    std::stack<int> teamSlotOrderStack;       // Stos do przechowywania kolejnoœci dodawania Pokemonów

    AlertDialog alertDialog;                   // Okno dialogowe do komunikatów i alertów
    int pendingSlotForAddition = -1;           // Slot oczekuj¹cy na dodanie Pokemona (-1 gdy brak)

    Button exitButton;                         // Przycisk wyjœcia
    Button removeButton;                       // Przycisk usuwania Pokemona z dru¿yny
    Button playButton;                         // Przycisk rozpoczêcia gry z wybran¹ dru¿yn¹
    Button saveTeamButton;                     // Przycisk zapisu dru¿yny

    const std::vector<Pokemon>& availablePokemons;  // Referencja do listy dostêpnych Pokemonów
    std::vector<sf::Texture> pokemonTextures;       // Tekstury Pokemonów do wyœwietlania

    std::string currentUsername;               // Nazwa zalogowanego u¿ytkownika

    // Enum definiuj¹cy, który element UI jest aktualnie aktywny/fokusowany
    enum class FocusedElement { Grid, Remove, Play, SaveTeam, Exit };
    FocusedElement focusedElement = FocusedElement::Grid;  // Domyœlny fokus na siatce wyboru

    unsigned int windowWidth;                  // Szerokoœæ okna
    unsigned int windowHeight;                 // Wysokoœæ okna
};
