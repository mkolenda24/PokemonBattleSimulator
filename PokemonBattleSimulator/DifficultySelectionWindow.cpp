#include "DifficultySelectionWindow.h" 
#include <iostream>                   

// Konstruktor: najpierw ³aduje czcionkê, potem inicjalizuje przyciski
DifficultySelectionWindow::DifficultySelectionWindow()
    : window(sf::VideoMode(400, 350), "Select Difficulty", sf::Style::Titlebar | sf::Style::Close),
    selectedDifficulty(Difficulty::None) // Domyœlnie brak wybranej trudnoœci
{
    // Za³aduj czcionkê, jeœli nie uda siê — wypisz b³¹d
    if (!font.loadFromFile("Fonts/pokemon_classic.ttf")) {
        std::cerr << "Error: Could not load font 'Fonts/pokemon_classic.ttf'!" << std::endl;
        // Tu mo¿na dorzuciæ obs³ugê b³êdu, np. wyj¹tek lub flagê b³êdu
    }

    // Inicjalizacja przycisków po za³adowaniu czcionki
    easyButton = Button(sf::Vector2f(300, 50), sf::Vector2f(50.f, 90.f), "Easy", font, 24);
    mediumButton = Button(sf::Vector2f(300, 50), sf::Vector2f(50.f, 150.f), "Medium", font, 24);
    hardButton = Button(sf::Vector2f(300, 50), sf::Vector2f(50.f, 210.f), "Hard", font, 24);
    exitButton = Button(sf::Vector2f(300, 50), sf::Vector2f(50.f, 270.f), "Exit", font, 24);

    // Ustaw tekst pytania
    questionText.setFont(font);
    questionText.setString("Select difficulty level:");
    questionText.setCharacterSize(22);
    questionText.setFillColor(sf::Color::White);

    // Wyœrodkuj tekst wzglêdem pozycji (200, 45)
    sf::FloatRect textRect = questionText.getLocalBounds();
    questionText.setOrigin(textRect.width / 2.f, textRect.height / 2.f);
    questionText.setPosition(200.f, 45.f);
}

// Metoda wyœwietla okno i czeka na wybór u¿ytkownika
DifficultySelectionWindow::Difficulty DifficultySelectionWindow::show() {
    selectedDifficulty = Difficulty::None; // Resetuj wybór

    // Jeœli okno zosta³o wczeœniej zamkniête (np. przy wielokrotnym wywo³aniu), to wypisz ostrze¿enie
    if (!window.isOpen()) {
        std::cerr << "Warning: DifficultySelectionWindow::show() called on a closed window." << std::endl;
        return Difficulty::None;
    }

    // G³ówna pêtla obs³uguj¹ca zdarzenia i rysowanie okna
    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close(); // Zamkniêcie okna, brak wyboru
            }

            if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
                sf::Vector2f mousePos(static_cast<float>(event.mouseButton.x), static_cast<float>(event.mouseButton.y));

                // SprawdŸ, czy klikniêto na któryœ z przycisków i ustaw odpowiedni¹ trudnoœæ
                if (easyButton.isMouseOver(mousePos)) {
                    selectedDifficulty = Difficulty::Easy;
                    window.close();
                }
                else if (mediumButton.isMouseOver(mousePos)) {
                    selectedDifficulty = Difficulty::Medium;
                    window.close();
                }
                else if (hardButton.isMouseOver(mousePos)) {
                    selectedDifficulty = Difficulty::Hard;
                    window.close();
                }
                else if (exitButton.isMouseOver(mousePos)) {
                    selectedDifficulty = Difficulty::None; // Wyjœcie bez wyboru
                    window.close();
                }
            }
        }

        // Rysowanie wszystkich elementów okna
        window.clear(sf::Color(30, 30, 30));
        window.draw(questionText);
        easyButton.draw(window);
        mediumButton.draw(window);
        hardButton.draw(window);
        exitButton.draw(window);
        window.display();
    }

    return selectedDifficulty; // Zwróæ wybrany poziom trudnoœci
}
