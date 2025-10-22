#include "LoadTeamScreen.h"
#include <iostream>
#include <fstream>
#include <filesystem>
#include "AlertDialog.h" 

using json = nlohmann::json;

LoadTeamScreen::LoadTeamScreen(const std::string& user) : username(user) {
    // Tworzymy okno SFML
    window.create(sf::VideoMode(900, 600), "Load / Delete Team", sf::Style::Titlebar | sf::Style::Close);
    window.setFramerateLimit(60);

    // £adujemy czcionkê
    if (!font.loadFromFile("Fonts/pokemon_classic.ttf")) {
        std::cerr << "Error: Could not load font for LoadTeamScreen!" << std::endl;
    }

    // Ustawienia tekstu tytu³u
    titleText.setFont(font);
    titleText.setString("Select a team to load or delete:");
    titleText.setCharacterSize(30);
    titleText.setPosition(50, 20);

    // Tworzymy przycisk powrotu
    backButton = Button(sf::Vector2f(200, 50), sf::Vector2f(300, 520), "Back", font, 24);

    // £adujemy dru¿yny z pliku
    loadTeamsFromFile();
}

void LoadTeamScreen::loadTeamsFromFile() {
    // Czyœcimy poprzednie dane i przyciski
    savedTeamsData.clear();
    teamButtons.clear();
    deleteButtons.clear();

    std::string saveFile = "saves/" + username + ".json";

    // Sprawdzamy czy plik istnieje
    if (!std::filesystem::exists(saveFile)) {
        titleText.setString("No saved teams found.");
        return;
    }

    // Wczytujemy plik JSON
    std::ifstream file(saveFile);
    json data;
    file >> data;
    file.close();

    // Sprawdzamy czy s¹ jakieœ zapisane dru¿yny
    if (!data.contains("savedTeams") || data["savedTeams"].empty()) {
        titleText.setString("No saved teams found.");
        return;
    }

    // Przetwarzamy dane dru¿yn z pliku
    for (const auto& teamJson : data["savedTeams"]) {
        SavedTeam team;
        team.teamName = teamJson["teamName"];
        team.pokemonNames = teamJson["pokemons"].get<std::vector<std::string>>();
        savedTeamsData.push_back(team);
    }

    // Tworzymy przyciski dla ka¿dej dru¿yny i osobne przyciski "Delete"
    float buttonWidth = 550.f;
    float buttonHeight = 50.f;
    float deleteButtonWidth = 200.f;
    float spacing = 15.f;
    float startY = 80.f;

    for (size_t i = 0; i < savedTeamsData.size(); ++i) {
        // Przycisk do za³adowania dru¿yny
        teamButtons.emplace_back(
            sf::Vector2f(buttonWidth, buttonHeight),
            sf::Vector2f(50, startY + i * (buttonHeight + spacing)),
            savedTeamsData[i].teamName,
            font, 24
        );
        // Przycisk do usuniêcia dru¿yny
        deleteButtons.emplace_back(
            sf::Vector2f(deleteButtonWidth, buttonHeight),
            sf::Vector2f(50 + buttonWidth + spacing, startY + i * (buttonHeight + spacing)),
            "Delete", font, 24
        );
    }
}

std::vector<std::string> LoadTeamScreen::run() {
    // G³ówna pêtla okna
    while (window.isOpen()) {
        handleEvents();
        render();
    }
    // Jeœli gracz wybra³ dru¿ynê, zwracamy jej Pokemony, w przeciwnym wypadku pusty wektor
    return selectionMade ? selectedTeamPokemonNames : std::vector<std::string>();
}

void LoadTeamScreen::handleEvents() {
    sf::Event event;
    while (window.pollEvent(event)) {
        if (event.type == sf::Event::Closed) {
            window.close();
        }

        if (event.type == sf::Event::MouseButtonPressed) {
            sf::Vector2f mousePos(static_cast<float>(event.mouseButton.x), static_cast<float>(event.mouseButton.y));

            if (backButton.isMouseOver(mousePos)) {
                window.close();
            }

            // Obs³uga klikniêæ przycisków "Load"
            for (size_t i = 0; i < teamButtons.size(); ++i) {
                if (teamButtons[i].isMouseOver(mousePos)) {
                    selectedTeamPokemonNames = savedTeamsData[i].pokemonNames;
                    selectionMade = true;
                    window.close();
                    return;
                }
            }

            // Obs³uga klikniêæ przycisków "Delete"
            for (size_t i = 0; i < deleteButtons.size(); ++i) {
                if (deleteButtons[i].isMouseOver(mousePos)) {
                    AlertDialog confirmationDialog;
                    std::string teamNameToDelete = savedTeamsData[i].teamName;

                    // Pokazujemy okno potwierdzenia usuniêcia
                    if (confirmationDialog.runModal("Delete team '" + teamNameToDelete + "'?", "Confirm", "Yes", "No")) {
                        deleteTeamAtIndex(i);
                    }
                    // Przerwij obs³ugê zdarzeñ po usuniêciu
                    return;
                }
            }
        }
    }
}

// Usuwa dru¿ynê z pliku na podstawie indeksu i odœwie¿a widok
void LoadTeamScreen::deleteTeamAtIndex(size_t index) {
    if (index >= savedTeamsData.size()) return;

    std::string saveFile = "saves/" + username + ".json";

    // Wczytujemy dane z pliku
    std::ifstream i_file(saveFile);
    json data;
    i_file >> data;
    i_file.close();

    // Usuwamy dru¿ynê z tablicy JSON
    data["savedTeams"].erase(index);

    // Zapisujemy zmienione dane z powrotem do pliku
    std::ofstream o_file(saveFile);
    o_file << data.dump(4);
    o_file.close();

    // Odœwie¿amy widok, aby pokazaæ zaktualizowan¹ listê dru¿yn
    loadTeamsFromFile();
}

void LoadTeamScreen::render() {
    window.clear(sf::Color(20, 20, 80));
    window.draw(titleText);

    // Rysujemy przyciski dru¿yn i usuwania
    for (auto& button : teamButtons) {
        button.draw(window);
    }
    for (auto& button : deleteButtons) {
        button.draw(window);
    }

    // Rysujemy przycisk powrotu
    backButton.draw(window);
    window.display();
}
