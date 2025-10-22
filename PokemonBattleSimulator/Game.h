#pragma once
#include <memory>
#include <vector>
#include <map>
#include <string>
#include <SFML/Graphics.hpp>

// Ekrany i klasy u¿ywane w grze
#include "TeamSelection.h"
#include "DifficultySelectionWindow.h"
#include "MainMenu.h"
#include "Battle.h"
#include "Pokemon.h"
#include "ProfileSelection.h"

// Nowy ekran po bitwie
#include "PostBattleScreen.h"

class Game {
public:
    // Stany gry
    enum class GameState {
        Initializing,
        MainMenu,
        TeamSelection,
        DifficultySelection,
        Battle,
        PostBattle,    // <-- Nowy stan po zakoñczonej bitwie
        Exiting
    };

    // Konstruktor inicjuj¹cy rozmiary okna
    Game(unsigned int width, unsigned int height);

    // G³ówna pêtla gry
    void run();

    // Funkcja zwracaj¹ca efekt skutecznoœci ataku wzglêdem typu przeciwnika
    float getEffectiveness(PokemonType attackType, PokemonType defenderType) const;

private:
    // Obs³uga zdarzeñ, logika oraz renderowanie
    void processEvents();
    void update(sf::Time deltaTime);
    void render();

    // Metody pomocnicze do zmiany stanów i zarz¹dzania ekranami
    void showTeamSelection();
    void showDifficultySelection();
    void startBattle();
    void resetGame();

    // £adowanie i przygotowanie danych o Pokemonach i typach
    void loadPokemonDatabase();
    PokemonType stringToPokemonType(const std::string& typeStr);
    void initializeTypeChart();
    std::vector<Pokemon> buildTeamFromNames(const std::vector<std::string>& teamNames);

    // Mapa typów i ich efektywnoœci
    std::map<PokemonType, std::map<PokemonType, float>> typeChart;

    // Okno SFML i jego rozmiary
    sf::RenderWindow window;
    unsigned int windowWidth;
    unsigned int windowHeight;

    // Aktualny stan gry
    GameState currentState;

    // Wynik ostatniej bitwy (u¿ywany np. w ekranie PostBattle)
    Battle::BattleResult lastBattleResult;

    // Flaga i dane dotycz¹ce u¿ytkownika
    bool bNeedsLogout = false;
    std::string currentUsername;

    // WskaŸniki na ró¿ne ekrany i komponenty gry
    std::unique_ptr<MainMenu> mainMenu;
    std::unique_ptr<TeamSelection> teamSelection;
    std::unique_ptr<DifficultySelectionWindow> difficultySelection;
    std::unique_ptr<Battle> battle;

    // Zespó³ wybrany przez gracza
    std::vector<Pokemon> selectedTeam;

    // Aktualnie wybrany poziom trudnoœci
    DifficultySelectionWindow::Difficulty currentDifficulty;

    // Wszystkie dostêpne Pokemony w grze
    std::vector<Pokemon> allAvailablePokemons;
};
