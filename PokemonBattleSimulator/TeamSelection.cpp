#include "TeamSelection.h"
#include <iostream>
#include <fstream>
#include <filesystem>
#include <thread> 
#include <nlohmann/json.hpp>
    
using json = nlohmann::json;

// Konstruktor klasy TeamSelection
TeamSelection::TeamSelection(unsigned int width, unsigned int height, const std::vector<Pokemon>& allPokemons, const std::string& username)
    : windowWidth(width),
    windowHeight(height),
    slotRow(6, static_cast<float>(width), 20.f),
    selectedGridIndex(0),
    alertDialog(),
    pendingSlotForAddition(-1),
    focusedElement(FocusedElement::Grid),
    availablePokemons(allPokemons),
    currentUsername(username)
{
    teamSlotPokemonIndices.assign(6, -1); // Inicjalizacja slotów dru¿yny na puste
    for (int i = 0; i < 6; ++i) {
        teamSlotFilled[i] = false;
    }

    float slotIconSize = 64.f;
    float spacing = 60.f;
    int columns = 8;

    float gridContentWidth = columns * slotIconSize + (columns > 0 ? (columns - 1) * spacing : 0);
    float gridStartX = (static_cast<float>(this->windowWidth) - gridContentWidth) / 2.f;
    float gridStartY = 150.f;

    pokemonTextures.reserve(availablePokemons.size());
    selectionGrid.reserve(availablePokemons.size());

    // £adowanie tekstur i tworzenie sprite'ów dla Pokemonów w siatce wyboru
    for (size_t i = 0; i < availablePokemons.size(); ++i) {
        sf::Texture texture;
        if (!texture.loadFromFile(availablePokemons[i].iconSelection)) {
            std::cerr << "Error: Could not load texture '" << availablePokemons[i].iconSelection << "'!" << std::endl;
        }
        pokemonTextures.push_back(std::move(texture));

        sf::Sprite sprite;
        sprite.setTexture(pokemonTextures.back());

        int row = static_cast<int>(i) / columns;
        int col = static_cast<int>(i) % columns;
        sprite.setPosition(
            gridStartX + col * (slotIconSize + spacing),
            gridStartY + row * (slotIconSize + spacing + 20.f)
        );
        selectionGrid.push_back(sprite);
    }

    // Konfiguracja prostok¹ta podœwietlaj¹cego
    highlightRect.setSize(sf::Vector2f(slotIconSize, slotIconSize));
    highlightRect.setFillColor(sf::Color::Transparent);
    highlightRect.setOutlineColor(sf::Color::Blue);
    highlightRect.setOutlineThickness(3.f);
    if (!selectionGrid.empty() && selectedGridIndex < selectionGrid.size()) {
        highlightRect.setPosition(selectionGrid[selectedGridIndex].getPosition());
    }

    // £adowanie czcionki
    if (!font.loadFromFile("Fonts/pokemon_classic.ttf")) {
        std::cerr << "Error: Could not load font 'Fonts/pokemon_classic.ttf'!" << std::endl;
    }

    // Inicjalizacja przycisków UI
    exitButton = Button(sf::Vector2f(150.f, 50.f), sf::Vector2f(static_cast<float>(this->windowWidth - 170), static_cast<float>(this->windowHeight - 70)), "Back", font, 20);
    removeButton = Button(sf::Vector2f(200.f, 50.f), sf::Vector2f(20.f, static_cast<float>(this->windowHeight - 70)), "Remove", font, 20);
    playButton = Button(sf::Vector2f(150.f, 50.f), sf::Vector2f(static_cast<float>(this->windowWidth / 2.f - 185.f), static_cast<float>(this->windowHeight - 70)), "Play", font, 20);
    saveTeamButton = Button(sf::Vector2f(200.f, 50.f), sf::Vector2f(static_cast<float>(this->windowWidth / 2.f - 15.f), static_cast<float>(this->windowHeight - 70)), "Save Team", font, 20);
}

// Obs³uga zdarzeñ (wejœcia u¿ytkownika)
TeamSelection::Result TeamSelection::handleEvent(sf::Event& event) {
    if (event.type == sf::Event::KeyPressed) {
        int gridSize = static_cast<int>(selectionGrid.size());
        int columns = 8;

        if (focusedElement == FocusedElement::Grid) {
            // Nawigacja po siatce strza³kami
            if (event.key.code == sf::Keyboard::Left) {
                if (selectedGridIndex % columns != 0) selectedGridIndex--;
            }
            else if (event.key.code == sf::Keyboard::Right) {
                if (selectedGridIndex % columns != columns - 1 && selectedGridIndex + 1 < gridSize) selectedGridIndex++;
            }
            else if (event.key.code == sf::Keyboard::Up) {
                if (selectedGridIndex >= columns) selectedGridIndex -= columns;
            }
            else if (event.key.code == sf::Keyboard::Down) {
                if (selectedGridIndex + columns < gridSize) {
                    selectedGridIndex += columns;
                }
                else {
                    focusedElement = FocusedElement::Play; // Przejœcie fokusu na przycisk "Play"
                }
            }
        }
        else { // Fokus na przyciskach
            // Nawigacja miêdzy przyciskami strza³kami
            if (event.key.code == sf::Keyboard::Up) {
                focusedElement = FocusedElement::Grid;
            }
            else if (event.key.code == sf::Keyboard::Right) {
                if (focusedElement == FocusedElement::Remove) focusedElement = FocusedElement::Play;
                else if (focusedElement == FocusedElement::Play) focusedElement = FocusedElement::SaveTeam;
                else if (focusedElement == FocusedElement::SaveTeam) focusedElement = FocusedElement::Exit;
            }
            else if (event.key.code == sf::Keyboard::Left) {
                if (focusedElement == FocusedElement::Exit) focusedElement = FocusedElement::SaveTeam;
                else if (focusedElement == FocusedElement::SaveTeam) focusedElement = FocusedElement::Play;
                else if (focusedElement == FocusedElement::Play) focusedElement = FocusedElement::Remove;
            }
        }

        if (event.key.code == sf::Keyboard::Enter) {
            if (focusedElement == FocusedElement::Grid && gridSize > 0) {
                handlePokemonSelection(); // Wybór Pokemona
            }
            else if (focusedElement == FocusedElement::Remove) {
                handlePokemonRemoval(); // Usuniêcie Pokemona
            }
            else if (focusedElement == FocusedElement::Play) {
                if (teamSlotOrderStack.size() == 6) return Result::Play; // Rozpoczêcie gry
                else alertDialog.runModal("You must select 6 Pokemon to play!", "Team Incomplete", "OK", "EXIT");
            }
            else if (focusedElement == FocusedElement::SaveTeam) {
                handleSaveTeam(); // Zapis dru¿yny
            }
            else if (focusedElement == FocusedElement::Exit) {
                return Result::Exit; // Wyjœcie
            }
        }
    }

    if (event.type == sf::Event::MouseButtonPressed) {
        if (event.mouseButton.button == sf::Mouse::Left) {
            sf::Vector2f mousePos(static_cast<float>(event.mouseButton.x), static_cast<float>(event.mouseButton.y));

            // Obs³uga klikniêæ przycisków mysz¹
            if (exitButton.isMouseOver(mousePos)) return Result::Exit;
            if (removeButton.isMouseOver(mousePos)) handlePokemonRemoval();

            if (playButton.isMouseOver(mousePos)) {
                if (teamSlotOrderStack.size() == 6) return Result::Play;
                else alertDialog.runModal("You must select 6 Pokemon\nto play!", "Team Incomplete", "OK", "EXIT");
            }

            if (teamSlotOrderStack.size() == 6 && saveTeamButton.isMouseOver(mousePos)) {
                handleSaveTeam();
            }

            // Obs³uga klikniêcia Pokemona w siatce
            for (size_t i = 0; i < selectionGrid.size(); ++i) {
                if (selectionGrid[i].getGlobalBounds().contains(mousePos)) {
                    selectedGridIndex = static_cast<int>(i);
                    focusedElement = FocusedElement::Grid;
                    handlePokemonSelection();
                    break;
                }
            }
        }
    }
    return Result::None;
}

// Rysowanie elementów interfejsu
void TeamSelection::draw(sf::RenderWindow& targetWindow) {
    slotRow.draw(targetWindow); // Rysowanie paska slotów dru¿yny

    // Rysowanie Pokemonów w siatce wyboru wraz z t³em i nazwami
    for (size_t i = 0; i < selectionGrid.size(); ++i) {
        sf::RectangleShape slotBg(sf::Vector2f(64.f, 64.f));
        slotBg.setPosition(selectionGrid[i].getPosition());
        slotBg.setFillColor(sf::Color(40, 40, 40));
        slotBg.setOutlineThickness(1.f);
        slotBg.setOutlineColor(sf::Color(80, 80, 80));
        targetWindow.draw(slotBg);
        targetWindow.draw(selectionGrid[i]);

        if (i < availablePokemons.size()) {
            sf::Text nameText(availablePokemons[i].name, font, 12);
            nameText.setFillColor(sf::Color::White);
            sf::FloatRect textRect = nameText.getLocalBounds();
            nameText.setOrigin(textRect.width / 2.f, 0);
            nameText.setPosition(selectionGrid[i].getPosition().x + 32.f, selectionGrid[i].getPosition().y + 66.f);
            targetWindow.draw(nameText);
        }
    }

    // Rysowanie prostok¹ta podœwietlaj¹cego wybrany element siatki
    if (focusedElement == FocusedElement::Grid && !selectionGrid.empty() && selectedGridIndex < selectionGrid.size()) {
        highlightRect.setPosition(selectionGrid[selectedGridIndex].getPosition());
        targetWindow.draw(highlightRect);
    }

    // Podœwietlanie przycisków na podstawie fokusu
    removeButton.setOutlineColor(focusedElement == FocusedElement::Remove ? sf::Color::Blue : sf::Color::White);
    playButton.setOutlineColor(focusedElement == FocusedElement::Play ? sf::Color::Blue : sf::Color::White);
    saveTeamButton.setOutlineColor(focusedElement == FocusedElement::SaveTeam ? sf::Color::Blue : sf::Color::White);
    exitButton.setOutlineColor(focusedElement == FocusedElement::Exit ? sf::Color::Blue : sf::Color::White);

    exitButton.draw(targetWindow);
    removeButton.draw(targetWindow);
    playButton.draw(targetWindow);

    // Rysowanie przycisku "Save Team" tylko, gdy dru¿yna jest pe³na
    if (teamSlotOrderStack.size() == 6) {
        saveTeamButton.draw(targetWindow);
    }
}

// Funkcja pomocnicza, która bêdzie wykonywana w osobnym w¹tku
void saveTeamToFileAsync(const std::string& username, const json& data_to_save, AlertDialog* dialog_ptr) {
    std::filesystem::path saveFile = "saves/" + username + ".json";
    std::ofstream o_file(saveFile);
    if (o_file.is_open()) {
        o_file << data_to_save.dump(4);
        o_file.close();
        // Po zakoñczeniu zapisu, mo¿emy wyœwietliæ komunikat (w g³ównym w¹tku, jeœli dialog jest modalny)
        // W realnej aplikacji SFML, trzeba by to obs³u¿yæ poprzez Event Queue/Callbacki do g³ównego w¹tku
        // Tutaj dla uproszczenia po prostu "udajemy" powiadomienie
        if (dialog_ptr) {
            std::cout << "Team saved successfully for user: " << username << std::endl; // Debug
            // dialog_ptr->runModal("Team saved successfully!", "Success", "OK", "EXIT"); // Wywo³anie w g³ównym w¹tku!
        } 
    }
    else {
        if (dialog_ptr) {
            std::cerr << "Error saving team for user: " << username << std::endl; // Debug
            // dialog_ptr->runModal("Failed to save team!", "Error", "OK", "EXIT"); // Wywo³anie w g³ównym w¹tku!
        }
    }
}

// Obs³uga zapisu dru¿yny do pliku JSON
void TeamSelection::handleSaveTeam() {
    if (teamSlotOrderStack.size() != 6) {
        alertDialog.runModal("You must have a full team of 6\nPokemon to save!", "Cannot Save", "OK", "EXIT");
        return;
    }

    std::filesystem::path saveFile = "saves/" + currentUsername + ".json";
    json data;

    // Wczytaj istniej¹ce dane lub utwórz nowe
    if (std::filesystem::exists(saveFile)) {
        std::ifstream i_file(saveFile);
        if (i_file.is_open()) {
            i_file >> data;
            i_file.close();
        }
        else {
            alertDialog.runModal("Could not open existing save file!", "Error", "OK", "EXIT");
            return;
        }

        // Sprawdzenie limitu dru¿yn
        if (data.contains("savedTeams") && data["savedTeams"].size() >= 5) {
            alertDialog.runModal("You can have a maximum of 5 saved teams.\nPlease delete a team to save a new one.", "Team Limit Reached", "OK", "EXIT");
            return;
        }
    }
    else {
        data["username"] = currentUsername;
        data["password"] = "";
        data["savedTeams"] = json::array();
    }

    // Tworzenie nowej dru¿yny i dodawanie do danych
    std::string teamName = "My Team " + std::to_string(data["savedTeams"].size() + 1);
    json newTeamJson;
    newTeamJson["teamName"] = teamName;
    json pokemonNames = json::array();
    for (int index : teamSlotPokemonIndices) {
        if (index != -1) {
            pokemonNames.push_back(availablePokemons[index].name);
        }
    }
    newTeamJson["pokemons"] = pokemonNames;
    data["savedTeams"].push_back(newTeamJson);

    
    // Tworzymy kopiê danych, które maj¹ zostaæ zapisane, aby w¹tek nie modyfikowa³ danych z g³ównego w¹tku
    json data_copy_for_thread = data;

    // Uruchamiamy nowy w¹tek do zapisu danych
    // Przekazujemy wskaŸnik do alertDialog, ale trzeba pamiêtaæ o w¹tkach
    // i ¿eby nie blokowaæ g³ównego w¹tku na operacje UI z drugiego w¹tku.
    // W praktyce, w SFML, nale¿a³oby wys³aæ zdarzenie do g³ównego w¹tku.
    std::thread save_thread(saveTeamToFileAsync, currentUsername, data_copy_for_thread, &alertDialog);
    save_thread.detach(); // od³¹czamy w¹tek, ¿eby dzia³a³ w tle niezale¿nie
    

    alertDialog.runModal("Saving team: " + teamName, "Saving", "OK", "EXIT");
}

// Obs³uga wyboru Pokemona z siatki do dodania do dru¿yny
void TeamSelection::handlePokemonSelection() {
    pendingSlotForAddition = -1;
    // ZnajdŸ pierwszy wolny slot
    for (int i = 0; i < 6; ++i) {
        if (!teamSlotFilled[i]) {
            pendingSlotForAddition = i;
            break;
        }
    }

    if (pendingSlotForAddition == -1) {
        alertDialog.runModal("All team slots are filled!", "Team Full", "OK", "EXIT");
        return;
    }

    // Potwierdzenie dodania i aktualizacja slotu
    if (alertDialog.runModal("Add this Pokemon to your team?")) {
        if (pendingSlotForAddition >= 0 && selectedGridIndex < pokemonTextures.size()) {
            teamSlotPokemonIndices[pendingSlotForAddition] = selectedGridIndex;
            slotRow.setPokemonTexture(pendingSlotForAddition, pokemonTextures[selectedGridIndex]);
            teamSlotFilled[pendingSlotForAddition] = true;
            teamSlotOrderStack.push(pendingSlotForAddition);
        }
    }
    pendingSlotForAddition = -1;
}

// Obs³uga usuniêcia ostatnio dodanego Pokemona z dru¿yny
void TeamSelection::handlePokemonRemoval() {
    if (teamSlotOrderStack.empty()) {
        alertDialog.runModal("No Pokemon to remove!", "Info", "OK", "EXIT");
        return;
    }

    // Potwierdzenie usuniêcia i aktualizacja slotu
    if (alertDialog.runModal("Remove last added Pokemon\nfrom your team?")) {
        if (!teamSlotOrderStack.empty()) {
            int slotToRemove = teamSlotOrderStack.top();
            slotRow.clearSlotTexture(slotToRemove);
            teamSlotFilled[slotToRemove] = false;
            teamSlotPokemonIndices[slotToRemove] = -1;
            teamSlotOrderStack.pop();
        }
    }
}

// Aktualizacja stanu elementów (np. pozycji podœwietlenia)
void TeamSelection::update() {
    if (focusedElement == FocusedElement::Grid && !selectionGrid.empty() && selectedGridIndex < selectionGrid.size()) {
        highlightRect.setPosition(selectionGrid[selectedGridIndex].getPosition());
    }
}

// Zwraca wektor Pokemonów wybranych do dru¿yny
std::vector<Pokemon> TeamSelection::getSelectedTeam() const {
    std::vector<Pokemon> team;
    team.reserve(6);
    for (int pokemonIndex : teamSlotPokemonIndices) {
        if (pokemonIndex != -1) {
            team.push_back(availablePokemons[pokemonIndex]);
        }
    }
    return team;
}