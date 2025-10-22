#include "Game.h"
#include "AuthMenu.h"
#include "LoginScreen.h"
#include "RegistrationScreen.h"
#include "LoadTeamScreen.h"
#include "Opponent.h"
#include <iostream>
#include <fstream>
#include <nlohmann/json.hpp>
#include <map>
#include <memory>
#include <filesystem>
#include <ctime>

using json = nlohmann::json;
StatusCondition stringToStatusCondition(const std::string& statusStr);

Game::Game(unsigned int width, unsigned int height)
    : windowWidth(width), windowHeight(height),
    currentState(GameState::Initializing),
    currentDifficulty(DifficultySelectionWindow::Difficulty::None) {
}

void Game::run() {
    // Inicjalizacja generatora liczb losowych
    srand(static_cast<unsigned int>(time(nullptr)));

    while (true) {
        AuthMenu authMenu(800, 500);
        AuthMenu::AuthAction action = authMenu.run();
        std::string loggedInUser;

        if (action == AuthMenu::AuthAction::Login) {
            LoginScreen loginScreen;
            loggedInUser = loginScreen.run();
            if (loggedInUser.empty()) continue;
        }
        else if (action == AuthMenu::AuthAction::Register) {
            RegistrationScreen registerScreen;
            loggedInUser = registerScreen.run();
            if (loggedInUser.empty()) {
                continue;
            }
        }
        else {
            break;
        }

        this->currentUsername = loggedInUser;

        std::string savePath = "saves/";
        std::string saveFile = savePath + this->currentUsername + ".json";
        if (!std::filesystem::exists(savePath)) {
            std::filesystem::create_directory(savePath);
        }
        if (std::filesystem::exists(saveFile)) {
            std::cout << "Welcome back, " << this->currentUsername << "!" << std::endl;
        }
        else {
            std::cout << "Save file for " << this->currentUsername << " not found. This might be an error if registration didn't create it." << std::endl;
        }

        window.create(sf::VideoMode(windowWidth, windowHeight), "PokeBattle Simulator");
        window.setFramerateLimit(60);
        loadPokemonDatabase();
        initializeTypeChart();
        mainMenu = std::make_unique<MainMenu>(static_cast<float>(windowWidth), static_cast<float>(windowHeight), this->currentUsername);
        currentState = GameState::MainMenu;

        bNeedsLogout = false;
        sf::Clock clock;

        while (currentState != GameState::Exiting && !bNeedsLogout && window.isOpen()) {
            sf::Time deltaTime = clock.restart();
            processEvents();
            update(deltaTime);
            render();
        }

        allAvailablePokemons.clear();
        selectedTeam.clear();
        if (window.isOpen()) {
            window.close();
        }

        if (currentState == GameState::Exiting) {
            break;
        }
    }
}

void Game::processEvents() {
    sf::Event event;
    while (window.pollEvent(event)) {
        if (event.type == sf::Event::Closed) {
            currentState = GameState::Exiting;
            return;
        }

        switch (currentState) {
        case GameState::MainMenu:
            if (mainMenu) {
                MainMenu::MenuAction menuAction = mainMenu->handleEvent(event);
                if (menuAction == MainMenu::MenuAction::Logout) {
                    bNeedsLogout = true;
                }
                else if (menuAction == MainMenu::MenuAction::NewTeam) {
                    mainMenu.reset();
                    showTeamSelection();
                }
                else if (menuAction == MainMenu::MenuAction::LoadTeam) {
                    LoadTeamScreen loadScreen(currentUsername);
                    std::vector<std::string> teamNames = loadScreen.run();

                    if (!teamNames.empty()) {
                        selectedTeam = buildTeamFromNames(teamNames);
                        mainMenu.reset();
                        showDifficultySelection();
                    }
                }
                else if (menuAction == MainMenu::MenuAction::Exit) {
                    currentState = GameState::Exiting;
                }
            }
            break;
        case GameState::TeamSelection:
            if (teamSelection) {
                TeamSelection::Result teamResult = teamSelection->handleEvent(event);
                if (teamResult == TeamSelection::Result::Play) {
                    selectedTeam = teamSelection->getSelectedTeam();
                    if (selectedTeam.size() == 6) {
                        teamSelection.reset();
                        showDifficultySelection();
                    }
                }
                else if (teamResult == TeamSelection::Result::Exit) {
                    resetGame();
                }
            }
            break;
        case GameState::Battle:
            if (battle) {
                battle->handleEvent(event);
            }
            break;
        default:
            break;
        }
    }
}

void Game::update(sf::Time deltaTime) {
    switch (currentState) {
    case GameState::MainMenu:
        if (mainMenu) mainMenu->update();
        break;
    case GameState::TeamSelection:
        if (teamSelection) teamSelection->update();
        break;
    case GameState::Battle:
        if (battle) {
            battle->update(deltaTime);
            Battle::BattleResult result = battle->getResult();
            if (result != Battle::BattleResult::Ongoing) {
                lastBattleResult = result;
                battle.reset();
                currentState = GameState::PostBattle;
            }
        }
        break;

    case GameState::PostBattle:
    {
        PostBattleScreen postBattleScreen(static_cast<float>(windowWidth), static_cast<float>(windowHeight), lastBattleResult);
        postBattleScreen.run();
        resetGame();
    }
    break;

    default:
        break;
    }
}

void Game::render() {
    window.clear(sf::Color::Black);
    switch (currentState) {
    case GameState::MainMenu:
        if (mainMenu) mainMenu->draw(window);
        break;
    case GameState::TeamSelection:
        if (teamSelection) teamSelection->draw(window);
        break;
    case GameState::Battle:
        if (battle) battle->draw(window);
        break;
    default:
        break;
    }
    window.display();
}

void Game::showTeamSelection() {
    teamSelection = std::make_unique<TeamSelection>(windowWidth, windowHeight, allAvailablePokemons, this->currentUsername);
    currentState = GameState::TeamSelection;
}

void Game::showDifficultySelection() {
    difficultySelection = std::make_unique<DifficultySelectionWindow>();
    currentDifficulty = difficultySelection->show();
    difficultySelection.reset();
    if (currentDifficulty != DifficultySelectionWindow::Difficulty::None) {
        startBattle();
    }
    else {
        resetGame();
    }
}

void Game::startBattle() {
    std::string opponent_file_path;
    switch (currentDifficulty) {
    case DifficultySelectionWindow::Difficulty::Easy:
        opponent_file_path = "data/easy_opponent.json";
        break;
    case DifficultySelectionWindow::Difficulty::Medium:
        opponent_file_path = "data/medium_opponent.json";
        break;
    case DifficultySelectionWindow::Difficulty::Hard:
        opponent_file_path = "data/hard_opponent.json";
        break;
    case DifficultySelectionWindow::Difficulty::None:
    default:
        std::cerr << "Error: No difficulty selected! Defaulting to easy team." << std::endl;
        opponent_file_path = "data/easy_opponent.json";
        break;
    }

    std::vector<Pokemon> opponentTeam;
    try {
        std::ifstream file(opponent_file_path);
        if (!file.is_open()) {
            throw std::runtime_error("Could not open opponent file: " + opponent_file_path);
        }
        json data = json::parse(file);
        std::vector<std::string> opponent_names = data.at("pokemons").get<std::vector<std::string>>();
        opponentTeam = buildTeamFromNames(opponent_names);
    }
    catch (const std::exception& e) {
        std::cerr << "CRITICAL ERROR: Failed to load opponent team from " << opponent_file_path
            << ". Reason: " << e.what() << std::endl;
        if (!allAvailablePokemons.empty()) {
            opponentTeam.push_back(allAvailablePokemons[0]);
        }
        else {
            return;
        }
    }

    auto opponentAI = std::make_unique<Opponent>(currentDifficulty);
    battle = std::make_unique<Battle>(windowWidth, windowHeight, selectedTeam, std::move(opponentTeam), this, std::move(opponentAI));
    currentState = GameState::Battle;
}

void Game::resetGame() {
    selectedTeam.clear();
    currentDifficulty = DifficultySelectionWindow::Difficulty::None;
    teamSelection.reset();
    battle.reset();
    mainMenu = std::make_unique<MainMenu>(static_cast<float>(windowWidth), static_cast<float>(windowHeight), this->currentUsername);
    currentState = GameState::MainMenu;
}

void Game::loadPokemonDatabase() {
    if (!allAvailablePokemons.empty()) {
        return;
    }

    try {
        std::ifstream file("data/pokemons.json");
        if (!file.is_open()) {
            std::cerr << "KRYTYCZNY BLAD: Nie mozna otworzyc pliku data/pokemons.json!" << std::endl;
            return;
        }
        json data = json::parse(file);
        for (const auto& pokemon_json : data) {
            Pokemon newPokemon(
                pokemon_json.at("name").get<std::string>(),
                stringToPokemonType(pokemon_json.at("type").get<std::string>()),
                pokemon_json.at("speed").get<int>(),
                pokemon_json.at("iconSelection").get<std::string>(),
                pokemon_json.at("iconBattleFront").get<std::string>(),
                pokemon_json.at("iconBattleBack").get<std::string>()
            );
            if (pokemon_json.contains("attacks")) {
                for (const auto& attack_json : pokemon_json.at("attacks")) {
                    std::string category = attack_json.at("category").get<std::string>();
                    int priority = attack_json.value("priority", 0);

                    if (category == "Damaging") {
                        newPokemon.addAttack(
                            std::make_unique<DamagingAttack>(
                                attack_json.at("name").get<std::string>(),
                                stringToPokemonType(attack_json.at("type").get<std::string>()),
                                attack_json.at("accuracy").get<int>(),
                                attack_json.at("power").get<int>(),
                                priority
                            )
                        );
                    }
                    else if (category == "Status" && attack_json.contains("effect")) {
                        newPokemon.addAttack(
                            std::make_unique<StatusEffectAttack>(
                                attack_json.at("name").get<std::string>(),
                                stringToPokemonType(attack_json.at("type").get<std::string>()),
                                attack_json.at("accuracy").get<int>(),
                                stringToStatusCondition(attack_json.at("effect").get<std::string>()),
                                priority
                            )
                        );
                    }
                }
            }
            allAvailablePokemons.push_back(std::move(newPokemon));
        }
    }
    catch (json::exception& e) {
        std::cerr << "KRYTYCZNY BLAD parsowania JSON: " << e.what() << std::endl;
    }
}

PokemonType Game::stringToPokemonType(const std::string& typeStr) {
    static const std::map<std::string, PokemonType> typeMap = {
        {"Normal", PokemonType::Normal}, {"Fire", PokemonType::Fire}, {"Water", PokemonType::Water},
        {"Grass", PokemonType::Grass}, {"Electric", PokemonType::Electric}, {"Ice", PokemonType::Ice},
        {"Fighting", PokemonType::Fighting}, {"Poison", PokemonType::Poison}, {"Ground", PokemonType::Ground},
        {"Flying", PokemonType::Flying}, {"Psychic", PokemonType::Psychic}, {"Bug", PokemonType::Bug},
        {"Rock", PokemonType::Rock}, {"Dragon", PokemonType::Dragon}, {"Dark", PokemonType::Dark},
        {"Steel", PokemonType::Steel}, {"Fairy", PokemonType::Fairy}
    };
    auto it = typeMap.find(typeStr);
    return (it != typeMap.end()) ? it->second : PokemonType::Normal;
}

void Game::initializeTypeChart() {
    // Resetuj macierz do wartoœci domyœlnych (1.0f)
    for (int i = 0; i <= static_cast<int>(PokemonType::Fairy); ++i) {
        for (int j = 0; j <= static_cast<int>(PokemonType::Fairy); ++j) {
            typeChart[static_cast<PokemonType>(i)][static_cast<PokemonType>(j)] = 1.0f;
        }
    }

    // Efektywnoœci 2x (super-effective)
    typeChart[PokemonType::Fire][PokemonType::Grass] = 2.0f;
    typeChart[PokemonType::Fire][PokemonType::Ice] = 2.0f;
    typeChart[PokemonType::Fire][PokemonType::Bug] = 2.0f;
    typeChart[PokemonType::Fire][PokemonType::Steel] = 2.0f;
    typeChart[PokemonType::Water][PokemonType::Fire] = 2.0f;
    typeChart[PokemonType::Water][PokemonType::Ground] = 2.0f;
    typeChart[PokemonType::Water][PokemonType::Rock] = 2.0f;
    typeChart[PokemonType::Grass][PokemonType::Water] = 2.0f;
    typeChart[PokemonType::Grass][PokemonType::Ground] = 2.0f;
    typeChart[PokemonType::Grass][PokemonType::Rock] = 2.0f;
    typeChart[PokemonType::Electric][PokemonType::Water] = 2.0f;
    typeChart[PokemonType::Electric][PokemonType::Flying] = 2.0f;
    typeChart[PokemonType::Ice][PokemonType::Grass] = 2.0f;
    typeChart[PokemonType::Ice][PokemonType::Ground] = 2.0f;
    typeChart[PokemonType::Ice][PokemonType::Flying] = 2.0f;
    typeChart[PokemonType::Ice][PokemonType::Dragon] = 2.0f;
    typeChart[PokemonType::Fighting][PokemonType::Normal] = 2.0f;
    typeChart[PokemonType::Fighting][PokemonType::Ice] = 2.0f;
    typeChart[PokemonType::Fighting][PokemonType::Rock] = 2.0f;
    typeChart[PokemonType::Fighting][PokemonType::Dark] = 2.0f;
    typeChart[PokemonType::Fighting][PokemonType::Steel] = 2.0f;
    typeChart[PokemonType::Poison][PokemonType::Grass] = 2.0f;
    typeChart[PokemonType::Poison][PokemonType::Fairy] = 2.0f;
    typeChart[PokemonType::Ground][PokemonType::Fire] = 2.0f;
    typeChart[PokemonType::Ground][PokemonType::Electric] = 2.0f;
    typeChart[PokemonType::Ground][PokemonType::Poison] = 2.0f;
    typeChart[PokemonType::Ground][PokemonType::Rock] = 2.0f;
    typeChart[PokemonType::Ground][PokemonType::Steel] = 2.0f;
    typeChart[PokemonType::Flying][PokemonType::Grass] = 2.0f;
    typeChart[PokemonType::Flying][PokemonType::Fighting] = 2.0f;
    typeChart[PokemonType::Flying][PokemonType::Bug] = 2.0f;
    typeChart[PokemonType::Psychic][PokemonType::Fighting] = 2.0f;
    typeChart[PokemonType::Psychic][PokemonType::Poison] = 2.0f;
    typeChart[PokemonType::Bug][PokemonType::Grass] = 2.0f;
    typeChart[PokemonType::Bug][PokemonType::Psychic] = 2.0f;
    typeChart[PokemonType::Bug][PokemonType::Dark] = 2.0f;
    typeChart[PokemonType::Rock][PokemonType::Fire] = 2.0f;
    typeChart[PokemonType::Rock][PokemonType::Ice] = 2.0f;
    typeChart[PokemonType::Rock][PokemonType::Flying] = 2.0f;
    typeChart[PokemonType::Rock][PokemonType::Bug] = 2.0f;
    typeChart[PokemonType::Dragon][PokemonType::Dragon] = 2.0f;
    typeChart[PokemonType::Dark][PokemonType::Psychic] = 2.0f;
    typeChart[PokemonType::Steel][PokemonType::Ice] = 2.0f;
    typeChart[PokemonType::Steel][PokemonType::Rock] = 2.0f;
    typeChart[PokemonType::Steel][PokemonType::Fairy] = 2.0f;
    typeChart[PokemonType::Fairy][PokemonType::Fighting] = 2.0f;
    typeChart[PokemonType::Fairy][PokemonType::Dragon] = 2.0f;
    typeChart[PokemonType::Fairy][PokemonType::Dark] = 2.0f;

    // Efektywnoœci 0.5x (not very effective)
    typeChart[PokemonType::Normal][PokemonType::Rock] = 0.5f;
    typeChart[PokemonType::Normal][PokemonType::Steel] = 0.5f;
    typeChart[PokemonType::Fire][PokemonType::Fire] = 0.5f;
    typeChart[PokemonType::Fire][PokemonType::Water] = 0.5f;
    typeChart[PokemonType::Fire][PokemonType::Rock] = 0.5f;
    typeChart[PokemonType::Fire][PokemonType::Dragon] = 0.5f;
    typeChart[PokemonType::Water][PokemonType::Water] = 0.5f;
    typeChart[PokemonType::Water][PokemonType::Grass] = 0.5f;
    typeChart[PokemonType::Water][PokemonType::Dragon] = 0.5f;
    typeChart[PokemonType::Grass][PokemonType::Fire] = 0.5f;
    typeChart[PokemonType::Grass][PokemonType::Grass] = 0.5f;
    typeChart[PokemonType::Grass][PokemonType::Poison] = 0.5f;
    typeChart[PokemonType::Grass][PokemonType::Flying] = 0.5f;
    typeChart[PokemonType::Grass][PokemonType::Bug] = 0.5f;
    typeChart[PokemonType::Grass][PokemonType::Dragon] = 0.5f;
    typeChart[PokemonType::Grass][PokemonType::Steel] = 0.5f;
    typeChart[PokemonType::Electric][PokemonType::Grass] = 0.5f;
    typeChart[PokemonType::Electric][PokemonType::Electric] = 0.5f;
    typeChart[PokemonType::Electric][PokemonType::Dragon] = 0.5f;
    typeChart[PokemonType::Ice][PokemonType::Fire] = 0.5f;
    typeChart[PokemonType::Ice][PokemonType::Water] = 0.5f;
    typeChart[PokemonType::Ice][PokemonType::Ice] = 0.5f;
    typeChart[PokemonType::Ice][PokemonType::Steel] = 0.5f;
    typeChart[PokemonType::Fighting][PokemonType::Poison] = 0.5f;
    typeChart[PokemonType::Fighting][PokemonType::Flying] = 0.5f;
    typeChart[PokemonType::Fighting][PokemonType::Psychic] = 0.5f;
    typeChart[PokemonType::Fighting][PokemonType::Bug] = 0.5f;
    typeChart[PokemonType::Fighting][PokemonType::Fairy] = 0.5f;
    typeChart[PokemonType::Poison][PokemonType::Poison] = 0.5f;
    typeChart[PokemonType::Poison][PokemonType::Ground] = 0.5f;
    typeChart[PokemonType::Poison][PokemonType::Rock] = 0.5f;
    typeChart[PokemonType::Ground][PokemonType::Grass] = 0.5f;
    typeChart[PokemonType::Ground][PokemonType::Bug] = 0.5f;
    typeChart[PokemonType::Flying][PokemonType::Electric] = 0.5f;
    typeChart[PokemonType::Flying][PokemonType::Rock] = 0.5f;
    typeChart[PokemonType::Flying][PokemonType::Steel] = 0.5f;
    typeChart[PokemonType::Psychic][PokemonType::Psychic] = 0.5f;
    typeChart[PokemonType::Psychic][PokemonType::Steel] = 0.5f;
    typeChart[PokemonType::Bug][PokemonType::Fire] = 0.5f;
    typeChart[PokemonType::Bug][PokemonType::Fighting] = 0.5f;
    typeChart[PokemonType::Bug][PokemonType::Poison] = 0.5f;
    typeChart[PokemonType::Bug][PokemonType::Flying] = 0.5f;
    typeChart[PokemonType::Bug][PokemonType::Steel] = 0.5f;
    typeChart[PokemonType::Bug][PokemonType::Fairy] = 0.5f;
    typeChart[PokemonType::Rock][PokemonType::Fighting] = 0.5f;
    typeChart[PokemonType::Rock][PokemonType::Ground] = 0.5f;
    typeChart[PokemonType::Rock][PokemonType::Steel] = 0.5f;
    typeChart[PokemonType::Dragon][PokemonType::Steel] = 0.5f;
    typeChart[PokemonType::Dark][PokemonType::Fighting] = 0.5f;
    typeChart[PokemonType::Dark][PokemonType::Dark] = 0.5f;
    typeChart[PokemonType::Dark][PokemonType::Fairy] = 0.5f;
    typeChart[PokemonType::Steel][PokemonType::Fire] = 0.5f;
    typeChart[PokemonType::Steel][PokemonType::Water] = 0.5f;
    typeChart[PokemonType::Steel][PokemonType::Electric] = 0.5f;
    typeChart[PokemonType::Steel][PokemonType::Steel] = 0.5f;
    typeChart[PokemonType::Fairy][PokemonType::Fire] = 0.5f;
    typeChart[PokemonType::Fairy][PokemonType::Poison] = 0.5f;
    typeChart[PokemonType::Fairy][PokemonType::Steel] = 0.5f;

    // Efektywnoœci 0x (immune)
    typeChart[PokemonType::Normal][PokemonType::Rock] = 0.5f;
    typeChart[PokemonType::Normal][PokemonType::Steel] = 0.5f;
    typeChart[PokemonType::Electric][PokemonType::Ground] = 0.0f;
    typeChart[PokemonType::Fighting][PokemonType::Flying] = 0.0f;
    typeChart[PokemonType::Poison][PokemonType::Steel] = 0.0f;
    typeChart[PokemonType::Ground][PokemonType::Flying] = 0.0f;
    typeChart[PokemonType::Psychic][PokemonType::Dark] = 0.0f;
    typeChart[PokemonType::Dragon][PokemonType::Fairy] = 0.0f;
}


float Game::getEffectiveness(PokemonType attackType, PokemonType defenderType) const {
    auto it_attack = typeChart.find(attackType);
    if (it_attack != typeChart.end()) {
        auto it_defender = it_attack->second.find(defenderType);
        if (it_defender != it_attack->second.end()) {
            return it_defender->second;
        }
    }
    return 1.0f;
}

StatusCondition stringToStatusCondition(const std::string& statusStr) {
    if (statusStr == "Poisoned") {
        return StatusCondition::Poisoned;
    }
    if (statusStr == "Paralyzed") {
        return StatusCondition::Paralyzed;
    }
    if (statusStr == "Burned") {
        return StatusCondition::Burned;
    }
    return StatusCondition::None;
}

std::vector<Pokemon> Game::buildTeamFromNames(const std::vector<std::string>& teamNames) {
    std::vector<Pokemon> team;
    team.reserve(teamNames.size());
    for (const std::string& name : teamNames) {
        bool found = false;
        for (const Pokemon& p : allAvailablePokemons) {
            if (p.name == name) {
                team.push_back(p);
                found = true;
                break;
            }
        }
        if (!found) {
            std::cerr << "Warning: Could not find a Pokemon named '" << name << "' in the database." << std::endl;
        }
    }
    return team;
}