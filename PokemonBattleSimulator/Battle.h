#pragma once

#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include <memory>
#include <queue>

#include "Pokemon.h"
#include "Button.h"

// Deklaracje wyprzedzaj¹ce
class Game;
class Opponent;

class Battle {
public:
    // Wynik bitwy
    enum class BattleResult { Ongoing, PlayerWon, OpponentWon, Forfeited };

    // Stan wejœciowy gracza
    enum class PlayerChoiceState { Root, SelectAttack, SelectPokemon, MustSwitch, Paused };

    // Faza tury
    enum class BattlePhase { ActionSelection, TurnExecution, EndOfTurn, FaintedSwitch, BattleOver };

    Battle(unsigned int width, unsigned int height,
        std::vector<Pokemon> playerTeam,
        std::vector<Pokemon> opponentTeam,
        Game* game,
        std::unique_ptr<Opponent> ai);

    ~Battle();

    // Obs³uga g³ównej pêtli bitwy
    void handleEvent(sf::Event& event);
    void update(sf::Time deltaTime);
    void draw(sf::RenderWindow& window);

    // Gettery
    BattleResult getResult() const;
    Game* getGamePtr() { return game_ptr; }

    // Metody raportuj¹ce efekty ataków
    void reportMiss(Pokemon* attacker);
    void reportDamage(Pokemon* defender, int damage, bool isCrit, float effectiveness);
    void reportStatusEffect(Pokemon* defender, StatusCondition effect);
    void reportFailure();

private:
    // Zdarzenia kolejki bitwy (np. animacje, ataki, prze³¹czenia)
    struct BattleEvent {
        enum class Type {
            ShowMessage,
            AnimateAttack,
            AnimateDamage,
            AnimateHP,
            AnimateFaint,
            AnimateSwitchIn,
            ExecutePlayerSwitch,
            CheckFaint,
            OpponentSwitch,
            EndOfTurnEffects,
            BattleFinished,
            ExecuteMove
        };

        Type type;
        std::string message;
        Pokemon* subjectPokemon = nullptr;
        Pokemon* targetPokemon = nullptr;
        int hpAfterDamage = 0;
        size_t switchInIndex = 0;
        float duration = 1.0f;
        const Attack* move_ptr = nullptr;
    };

    // Przetwarzanie zdarzeñ w kolejce
    void processEventQueue(sf::Time deltaTime);
    void executeMove(Pokemon* attacker, Pokemon* defender, const Attack* move);

    // Wybory gracza i logika faz
    void processSelection();
    void setupUI();
    void loadPokemonAssets();
    void updateUIForNewPokemon();
    void updateTurnCounterText();
    void updateHPBars(sf::Time deltaTime);
    void updateActionMenu();
    bool isTeamWiped(const std::vector<int>& teamHP) const;

    void beginTurn();
    void executeSwitchPokemon(size_t teamIndex);
    void handleEndOfTurn();
    void handleFaintedPokemon();
    void handleFaintedPokemonSwitch();

    // === Kolejka zdarzeñ ===
    std::queue<BattleEvent> eventQueue;
    sf::Clock eventClock;
    bool isEventProcessing = false;
    BattleEvent currentEvent;

    // === Efekty graficzne ===
    sf::Color damageFlashColor = sf::Color(255, 100, 100);
    sf::Vector2f playerPokemonOriginalPos;
    sf::Vector2f opponentPokemonOriginalPos;
    float playerDisplayedHP;
    float opponentDisplayedHP;
    float playerTargetHP;
    float opponentTargetHP;
    bool isAnimatingHP = false;

    // === Stan bitwy ===
    BattleResult result;
    PlayerChoiceState choiceState;
    BattlePhase currentPhase;
    int turnCount;
    size_t selectedMenuIndex;
    int playerActionChoice = -1;
    int opponentActionChoice = -1;

    std::unique_ptr<Opponent> opponentAI;

    // === Wymiary okna ===
    unsigned int windowWidth;
    unsigned int windowHeight;

    // === Odniesienie do gry g³ównej ===
    Game* game_ptr;

    // === Dane dru¿yn ===
    std::vector<Pokemon> playerTeam;
    std::vector<Pokemon> opponentTeam;
    std::vector<int> playerTeamHP;
    std::vector<int> opponentTeamHP;

    Pokemon* currentPlayerPokemon;
    Pokemon* currentOpponentPokemon;
    size_t currentPlayerPokemonIndex;
    size_t currentOpponentPokemonIndex;

    // === UI i grafika ===
    sf::Font font;
    sf::Sprite playerPokemonSprite, opponentPokemonSprite;
    sf::Texture playerPokemonTexture, opponentPokemonTexture;
    sf::Texture backgroundTexture;
    sf::Sprite backgroundSprite;

    // Pasek komunikatu i akcji
    sf::RectangleShape messageBox;
    sf::RectangleShape actionBox;

    // Teksty i informacje
    sf::Text playerPokemonName, playerPokemonHPText, turnCountText;
    sf::Text opponentPokemonName, opponentPokemonHPText;
    sf::Text messageText;

    // Przyciskowe menu akcji
    std::vector<Button> actionButtons;

    // Pasek ¿ycia
    sf::RectangleShape playerHPBarBack, playerHPBarFront;
    sf::RectangleShape opponentHPBarBack, opponentHPBarFront;
};
