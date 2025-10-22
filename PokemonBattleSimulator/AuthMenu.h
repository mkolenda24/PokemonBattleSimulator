#pragma once

#include <SFML/Graphics.hpp>
#include "Button.h"
#include "AlertDialog.h"

class AuthMenu {
public:
    enum class AuthAction {
        None,
        Login,
        Register,
        Exit
    };

    AuthMenu(float width, float height);

    // Uruchamia menu i zwraca wybran¹ akcjê
    AuthAction run();

private:
    void handleEvents();
    void render();

    sf::RenderWindow window;
    sf::Font font;
    sf::Text titleText;

    Button loginButton;
    Button registerButton;
    Button exitButton;

    AlertDialog alertDialog;

    AuthAction chosenAction = AuthAction::None;
};
