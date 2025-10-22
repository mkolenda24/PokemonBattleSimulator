// Plik: MainMenu.cpp
#include "MainMenu.h"

// Konstruktor klasy MainMenu
// Inicjalizuje menu, ³aduje fonty, t³o, tworzy tytu³ i przyciski menu
MainMenu::MainMenu(float width, float height, const std::string& username) : selectedOptionIndex(0) {
    // Wczytaj czcionkê dla przycisków menu
    if (!fontOption.loadFromFile("Fonts/pokemon_classic.ttf")) {
        std::cerr << "Error: Could not load font for MainMenu Buttons!" << std::endl;
        return;
    }

    // Wczytaj czcionkê dla tytu³u
    if (!fontTitle.loadFromFile("Fonts/pokemon_solid.ttf")) {
        std::cerr << "Error: Could not load font for MainMenu Title!" << std::endl;
    }

    // Wczytaj teksturê t³a menu
    if (!backgroundTexture.loadFromFile("Images/menu_icons/background.jpg")) {
        std::cerr << "Error: Could not load background image!" << std::endl;
    }
    backgroundSprite.setTexture(backgroundTexture);

    // Ustawienia tekstu tytu³u gry
    title.setFont(fontTitle);
    title.setString("PokeBattle Simulator");
    title.setCharacterSize(90);
    title.setOutlineThickness(10);
    title.setOutlineColor(sf::Color(0, 0, 190)); // Granatowy obrys
    title.setFillColor(sf::Color(254, 233, 0));  // ¯ó³ty kolor wype³nienia
    // Wyœrodkowanie tytu³u poziomo
    title.setPosition(sf::Vector2f(width / 2 - title.getGlobalBounds().width / 2, height / 5));

    // Tekst powitalny z nazw¹ zalogowanego u¿ytkownika
    welcomeText.setFont(fontOption);
    welcomeText.setString("Logged in as: " + username);
    welcomeText.setCharacterSize(20);
    welcomeText.setFillColor(sf::Color::White);
    // Ustawienie pozycji tekstu tak, by by³ wyrównany do prawego górnego rogu
    sf::FloatRect textRect = welcomeText.getLocalBounds();
    welcomeText.setOrigin(textRect.left + textRect.width, textRect.top);
    welcomeText.setPosition(width - 20, 20);

    // Lista opcji menu
    std::vector<std::string> options = { "New Team", "Load Team", "Logout", "Exit" };
    float buttonWidth = 400.f;
    float buttonHeight = 60.f;
    float spacing = 20.f;
    float startY = height / 2.3f;

    // Tworzenie przycisków menu i ustawianie ich pozycji
    for (size_t i = 0; i < options.size(); ++i) {
        sf::Vector2f buttonPos(width / 2 - buttonWidth / 2, startY + i * (buttonHeight + spacing));
        menuButtons.emplace_back(
            sf::Vector2f(buttonWidth, buttonHeight),
            buttonPos,
            options[i],
            fontOption,
            30
        );
    }
}

// Obs³uga zdarzeñ dla menu, zwraca wybran¹ akcjê na podstawie klawiatury lub myszki
MainMenu::MenuAction MainMenu::handleEvent(sf::Event& event) {
    if (event.type == sf::Event::KeyPressed) {
        if (event.key.code == sf::Keyboard::Up) {
            moveUp(); // Przesuñ zaznaczenie w górê
        }
        else if (event.key.code == sf::Keyboard::Down) {
            moveDown(); // Przesuñ zaznaczenie w dó³
        }
        else if (event.key.code == sf::Keyboard::Enter) {
            // Wybierz akcjê na podstawie zaznaczonej opcji
            if (selectedOptionIndex == 0) return MenuAction::NewTeam;
            if (selectedOptionIndex == 1) return MenuAction::LoadTeam;
            if (selectedOptionIndex == 2) return MenuAction::Logout;
            if (selectedOptionIndex == 3) return MenuAction::Exit;
        }
    }

    if (event.type == sf::Event::MouseButtonPressed) {
        if (event.mouseButton.button == sf::Mouse::Left) {
            sf::Vector2f mousePos(static_cast<float>(event.mouseButton.x), static_cast<float>(event.mouseButton.y));
            // SprawdŸ czy klikniêto na któryœ przycisk i wykonaj odpowiedni¹ akcjê
            for (size_t i = 0; i < menuButtons.size(); ++i) {
                if (menuButtons[i].isMouseOver(mousePos)) {
                    selectedOptionIndex = i; // Zaktualizuj zaznaczenie
                    if (i == 0) return MenuAction::NewTeam;
                    if (i == 1) return MenuAction::LoadTeam;
                    if (i == 2) return MenuAction::Logout;
                    if (i == 3) return MenuAction::Exit;
                }
            }
        }
    }
    return MenuAction::None; // Brak wybranej akcji
}

// Aktualizuje stan menu, zmienia wygl¹d zaznaczonego przycisku
void MainMenu::update() {
    for (size_t i = 0; i < menuButtons.size(); ++i) {
        if (i == selectedOptionIndex) {
            // Podœwietlenie wybranego przycisku na ¿ó³to i pogrubienie obrysu
            menuButtons[i].setOutlineColor(sf::Color::Yellow);
            menuButtons[i].setOutlineThickness(4.f);
        }
        else {
            // Przywrócenie domyœlnego wygl¹du przycisków
            menuButtons[i].setOutlineColor(sf::Color::White);
            menuButtons[i].setOutlineThickness(2.f);
        }
    }
}

// Rysowanie elementów menu na oknie renderowania
void MainMenu::draw(sf::RenderWindow& targetWindow) {
    // Rysowanie t³a i tytu³u gry
    targetWindow.draw(backgroundSprite);
    targetWindow.draw(title);

    // Rysowanie przycisków menu
    for (const auto& button : menuButtons) {
        button.draw(targetWindow);
    }

    // Rysowanie tekstu powitalnego z nazw¹ u¿ytkownika
    targetWindow.draw(welcomeText);
}

// Przesuniêcie zaznaczenia w menu o jedn¹ pozycjê w górê
void MainMenu::moveUp() {
    if (selectedOptionIndex > 0) {
        selectedOptionIndex--;
    }
    else {
        // Jeœli na górze, przejdŸ na dó³ listy (pêtla)
        selectedOptionIndex = menuButtons.size() - 1;
    }
}

// Przesuniêcie zaznaczenia w menu o jedn¹ pozycjê w dó³
void MainMenu::moveDown() {
    if (selectedOptionIndex < menuButtons.size() - 1) {
        selectedOptionIndex++;
    }
    else {
        // Jeœli na dole, przejdŸ na pocz¹tek listy (pêtla)
        selectedOptionIndex = 0;
    }
}
