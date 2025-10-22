#include "AuthMenu.h"
#include <iostream>

AuthMenu::AuthMenu(float width, float height) {
    window.create(sf::VideoMode(static_cast<unsigned int>(width), static_cast<unsigned int>(height)),
        "Welcome!", sf::Style::Titlebar | sf::Style::Close);
    window.setFramerateLimit(60);

    if (!font.loadFromFile("Fonts/pokemon_classic.ttf")) {
        std::cerr << "Error: Could not load font for AuthMenu!" << std::endl;
    }

    titleText.setFont(font);
    titleText.setString("PokeBattle Simulator");
    titleText.setCharacterSize(40);
    titleText.setFillColor(sf::Color::White);

    sf::FloatRect textRect = titleText.getLocalBounds();
    titleText.setOrigin(textRect.left + textRect.width / 2.f, textRect.top + textRect.height / 2.f);
    titleText.setPosition(width / 2.f, height / 5.f);

    float buttonWidth = 300.f;
    float buttonHeight = 60.f;
    float spacing = 20.f;
    float startY = 180.f;
    float centerX = width / 2.f - buttonWidth / 2.f;

    loginButton = Button({ buttonWidth, buttonHeight }, { centerX, startY }, "Login", font, 28);
    registerButton = Button({ buttonWidth, buttonHeight }, { centerX, startY + buttonHeight + spacing }, "Register", font, 28);
    exitButton = Button({ buttonWidth, buttonHeight }, { centerX, startY + 2 * (buttonHeight + spacing) }, "Exit", font, 28);
}

AuthMenu::AuthAction AuthMenu::run() {
    while (window.isOpen()) {
        handleEvents();
        render();
    }
    return chosenAction;
}

void AuthMenu::handleEvents() {
    sf::Event event;
    while (window.pollEvent(event)) {
        if (event.type == sf::Event::Closed) {
            chosenAction = AuthAction::Exit;
            window.close();
        }

        if (event.type == sf::Event::MouseButtonPressed) {
            sf::Vector2f mousePos(static_cast<float>(event.mouseButton.x), static_cast<float>(event.mouseButton.y));

            if (loginButton.isMouseOver(mousePos)) {
                chosenAction = AuthAction::Login;
                window.close();
            }
            else if (registerButton.isMouseOver(mousePos)) {
                chosenAction = AuthAction::Register;
                window.close();
            }
            else if (exitButton.isMouseOver(mousePos)) {
                bool confirm = alertDialog.runModal("Are you sure you want to exit?", "Confirm Exit", "Yes", "No");
                if (confirm) {
                    chosenAction = AuthAction::Exit;
                    window.close();
                }
            }
        }
    }
}

void AuthMenu::render() {
    window.clear(sf::Color(20, 20, 80));
    window.draw(titleText);
    loginButton.draw(window);
    registerButton.draw(window);
    exitButton.draw(window);
    window.display();
}
