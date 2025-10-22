#include "Battle.h"
#include "Opponent.h"
#include "Game.h"
#include <iostream>
#include <numeric>
#include <chrono>
#include <algorithm>
#include <cstdlib>

// Konwertuje typ Pokemona na kolor SFML
sf::Color typeToColor(PokemonType type) {
    switch (type) {
    case PokemonType::Fire: return sf::Color(240, 128, 48);
    case PokemonType::Water: return sf::Color(104, 144, 240);
    case PokemonType::Grass: return sf::Color(120, 200, 80);
    case PokemonType::Electric: return sf::Color(248, 208, 48);
    case PokemonType::Psychic: return sf::Color(248, 88, 136);
    case PokemonType::Dragon: return sf::Color(112, 56, 248);
    case PokemonType::Dark: return sf::Color(112, 88, 72);
    case PokemonType::Fairy: return sf::Color(238, 153, 172);
    case PokemonType::Rock: return sf::Color(184, 160, 56);
    case PokemonType::Ground: return sf::Color(224, 192, 104);
    case PokemonType::Steel: return sf::Color(184, 184, 208);
    case PokemonType::Ice: return sf::Color(152, 216, 216);
    case PokemonType::Fighting: return sf::Color(192, 48, 40);
    case PokemonType::Poison: return sf::Color(160, 64, 160);
    case PokemonType::Flying: return sf::Color(168, 144, 240);
    case PokemonType::Bug: return sf::Color(168, 184, 32);
    default: return sf::Color(168, 168, 120);
    }
}

// Konstruktor klasy Battle
Battle::Battle(unsigned int width, unsigned int height, std::vector<Pokemon> pTeam, std::vector<Pokemon> oTeam, Game* game, std::unique_ptr<Opponent> ai)
    : windowWidth(width), windowHeight(height), playerTeam(std::move(pTeam)), opponentTeam(std::move(oTeam)),
    result(BattleResult::Ongoing), choiceState(PlayerChoiceState::Root), currentPhase(BattlePhase::ActionSelection),
    turnCount(1), selectedMenuIndex(0), game_ptr(game), opponentAI(std::move(ai)), isEventProcessing(false)
{
    currentPlayerPokemonIndex = 0;
    currentOpponentPokemonIndex = 0;
    currentPlayerPokemon = &playerTeam[currentPlayerPokemonIndex];
    currentOpponentPokemon = &opponentTeam[currentOpponentPokemonIndex];
    playerTeamHP.assign(playerTeam.size(), 100);
    opponentTeamHP.assign(opponentTeam.size(), 100);
    playerTargetHP = 100.f;
    opponentTargetHP = 100.f;
    playerDisplayedHP = playerTargetHP;
    opponentDisplayedHP = opponentTargetHP;

    if (!font.loadFromFile("Fonts/pokemon_classic.ttf")) {
        std::cerr << "Blad ladowania czcionki w Battle!" << std::endl;
    }
    if (!backgroundTexture.loadFromFile("Images/battle_background.png")) {
        std::cerr << "Blad ladowania tla bitwy!" << std::endl;
    }
    backgroundSprite.setTexture(backgroundTexture);

    setupUI();
    loadPokemonAssets();
    playerPokemonOriginalPos = playerPokemonSprite.getPosition();
    opponentPokemonOriginalPos = opponentPokemonSprite.getPosition();
    updateUIForNewPokemon();
    messageText.setString("What will " + currentPlayerPokemon->name + " do?");
}

Battle::~Battle() = default;

void Battle::reportMiss(Pokemon* attacker) {
    eventQueue.push({ BattleEvent::Type::ShowMessage, attacker->name + "'s attack missed!", nullptr, nullptr, 0, 0, 1.0f });
}

void Battle::reportFailure() {
    eventQueue.push({ BattleEvent::Type::ShowMessage, "But it failed!", nullptr, nullptr, 0, 0, 1.0f });
}

void Battle::reportDamage(Pokemon* defender, int damage, bool isCrit, float effectiveness) {
    int& defenderHP = (defender == currentPlayerPokemon) ? playerTeamHP[currentPlayerPokemonIndex] : opponentTeamHP[currentOpponentPokemonIndex];
    int hpAfterDamage = std::max(0, defenderHP - damage);

    eventQueue.push({ BattleEvent::Type::AnimateDamage, "", nullptr, defender, 0, 0, 0.5f });
    eventQueue.push({ BattleEvent::Type::AnimateHP, "", nullptr, defender, hpAfterDamage, 0, 1.0f });

    if (isCrit) { eventQueue.push({ BattleEvent::Type::ShowMessage, "A critical hit!", nullptr, nullptr, 0, 0, 1.0f }); }
    if (effectiveness > 1.5f) { eventQueue.push({ BattleEvent::Type::ShowMessage, "It's super effective!", nullptr, nullptr, 0, 0, 1.0f }); }
    else if (effectiveness < 0.8f && effectiveness > 0.1f) { eventQueue.push({ BattleEvent::Type::ShowMessage, "It's not very effective...", nullptr, nullptr, 0, 0, 1.0f }); }
    else if (effectiveness < 0.1f) { eventQueue.push({ BattleEvent::Type::ShowMessage, "It had no effect!", nullptr, nullptr, 0, 0, 1.0f }); }
    defenderHP = hpAfterDamage;
}

void Battle::reportStatusEffect(Pokemon* defender, StatusCondition effect) {
    std::string msg;
    switch (effect) {
    case StatusCondition::Poisoned:
        msg = defender->name + " was poisoned!";
        break;
    case StatusCondition::Paralyzed:
        msg = defender->name + " is paralyzed!";
        break;
    case StatusCondition::Burned:
        msg = defender->name + " was burned!";
        break;
    case StatusCondition::None:
        return;
    }
    if (!msg.empty()) {
        eventQueue.push({ BattleEvent::Type::ShowMessage, msg, nullptr, nullptr, 0, 0, 1.0f });
    }
}

void Battle::executeMove(Pokemon* attacker, Pokemon* defender, const Attack* move) {
    if (result != BattleResult::Ongoing) return;
    int attackerHP = (attacker == currentPlayerPokemon) ? playerTeamHP[currentPlayerPokemonIndex] : opponentTeamHP[currentOpponentPokemonIndex];
    if (attackerHP <= 0) {
        return;
    }

    // Sprawdzenie parali¿u
    if (attacker->getStatus() == StatusCondition::Paralyzed) {
        if ((rand() % 4) == 0) { // 25% szans na pe³ny parali¿
            eventQueue.push({ BattleEvent::Type::ShowMessage, attacker->name + " is fully paralyzed!", nullptr, nullptr, 0, 0, 1.0f });
            return; // Pominiêcie ruchu
        }
    }

    eventQueue.push({ BattleEvent::Type::ShowMessage, attacker->name + " used " + move->name + "!", nullptr, nullptr, 0, 0, 1.0f });
    eventQueue.push({ BattleEvent::Type::AnimateAttack, "", attacker, nullptr, 0, 0, 1.0f });
    move->clone()->execute(*this, *attacker, *defender);
}

void Battle::processSelection() {
    if (choiceState == PlayerChoiceState::Root) {
        if (selectedMenuIndex == 0) { choiceState = PlayerChoiceState::SelectAttack; }
        else if (selectedMenuIndex == 1) { choiceState = PlayerChoiceState::SelectPokemon; }
        else if (selectedMenuIndex == 2) { result = BattleResult::Forfeited; }
        updateActionMenu();
    }
    else if (choiceState == PlayerChoiceState::SelectAttack) {
        playerActionChoice = static_cast<int>(selectedMenuIndex);
        choiceState = PlayerChoiceState::Paused;
        updateActionMenu();
        beginTurn();
    }
    else if (choiceState == PlayerChoiceState::SelectPokemon || choiceState == PlayerChoiceState::MustSwitch) {
        if (playerTeamHP[selectedMenuIndex] > 0 && selectedMenuIndex != currentPlayerPokemonIndex) {
            executeSwitchPokemon(selectedMenuIndex);
        }
    }
}

void Battle::handleEvent(sf::Event& event) {
    if (currentPhase != BattlePhase::ActionSelection || !eventQueue.empty() || isEventProcessing) { return; }
    if (event.type != sf::Event::KeyPressed && event.type != sf::Event::MouseButtonPressed) { return; }

    if (event.type == sf::Event::KeyPressed) {
        if (event.key.code == sf::Keyboard::Enter) {
            processSelection();
            return;
        }
        size_t buttonCount = actionButtons.size();
        if (buttonCount == 0) return;
        size_t buttonsPerRow = 2;
        if (event.key.code == sf::Keyboard::Down) { if (selectedMenuIndex + buttonsPerRow < buttonCount) selectedMenuIndex += buttonsPerRow; }
        else if (event.key.code == sf::Keyboard::Up) { if (selectedMenuIndex >= buttonsPerRow) selectedMenuIndex -= buttonsPerRow; }
        else if (event.key.code == sf::Keyboard::Right) { if ((selectedMenuIndex + 1) % buttonsPerRow != 0 && selectedMenuIndex + 1 < buttonCount) selectedMenuIndex++; }
        else if (event.key.code == sf::Keyboard::Left) { if (selectedMenuIndex % buttonsPerRow != 0) selectedMenuIndex--; }
    }
    else if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
        sf::Vector2f mousePos(static_cast<float>(event.mouseButton.x), static_cast<float>(event.mouseButton.y));
        for (size_t i = 0; i < actionButtons.size(); ++i) {
            if (actionButtons[i].isMouseOver(mousePos)) {
                if (actionButtons[i].getFillColor() == sf::Color(100, 100, 100)) continue;
                selectedMenuIndex = i;
                processSelection();
                break;
            }
        }
    }
}

void Battle::update(sf::Time deltaTime) {
    updateHPBars(deltaTime);
    processEventQueue(deltaTime);
}

void Battle::processEventQueue(sf::Time deltaTime) {
    if (isEventProcessing) {
        float elapsed = eventClock.getElapsedTime().asSeconds();
        float progress = (currentEvent.duration > 0.f) ? std::min(1.0f, elapsed / currentEvent.duration) : 1.0f;

        switch (currentEvent.type) {
        case BattleEvent::Type::AnimateAttack: {
            sf::Sprite* attackerSprite = (currentEvent.subjectPokemon == currentPlayerPokemon) ? &playerPokemonSprite : &opponentPokemonSprite;
            sf::Vector2f originalPos = (currentEvent.subjectPokemon == currentPlayerPokemon) ? playerPokemonOriginalPos : opponentPokemonOriginalPos;
            float moveOffset = (currentEvent.subjectPokemon == currentPlayerPokemon) ? 50.f : -50.f;
            if (progress < 0.5f) { attackerSprite->setPosition(originalPos + sf::Vector2f(moveOffset * progress * 2.f, 0)); }
            else { attackerSprite->setPosition(originalPos + sf::Vector2f(moveOffset * (1.f - (progress - 0.5f) * 2.f), 0)); }
            break;
        }
        case BattleEvent::Type::AnimateDamage: {
            sf::Sprite* targetSprite = (currentEvent.targetPokemon == currentPlayerPokemon) ? &playerPokemonSprite : &opponentPokemonSprite;
            bool isVisible = static_cast<int>(elapsed / 0.1f) % 2 == 0;
            targetSprite->setColor(isVisible ? sf::Color::White : damageFlashColor);
            break;
        }
        case BattleEvent::Type::AnimateFaint: {
            sf::Sprite* targetSprite = (currentEvent.subjectPokemon == currentPlayerPokemon) ? &playerPokemonSprite : &opponentPokemonSprite;
            sf::Uint8 alpha = static_cast<sf::Uint8>(255 * (1.f - progress));
            targetSprite->setColor(sf::Color(255, 255, 255, alpha));
            break;
        }
        case BattleEvent::Type::AnimateSwitchIn: {
            sf::Sprite* targetSprite = (currentEvent.subjectPokemon == currentPlayerPokemon) ? &playerPokemonSprite : &opponentPokemonSprite;
            sf::Uint8 alpha = static_cast<sf::Uint8>(255 * progress);
            targetSprite->setColor(sf::Color(255, 255, 255, alpha));
            break;
        }
        default:
            break;
        }

        if (progress >= 1.0f) {
            isEventProcessing = false;
            switch (currentEvent.type) {
            case BattleEvent::Type::AnimateHP: {
                int targetHP = (currentEvent.targetPokemon == currentPlayerPokemon) ? playerTeamHP[currentPlayerPokemonIndex] : opponentTeamHP[currentOpponentPokemonIndex];
                if (targetHP <= 0) {
                    handleFaintedPokemon();
                }
                break;
            }
            case BattleEvent::Type::AnimateAttack:
            case BattleEvent::Type::AnimateSwitchIn:
                if (currentEvent.subjectPokemon) {
                    sf::Sprite* subjectSprite = (currentEvent.subjectPokemon == currentPlayerPokemon) ? &playerPokemonSprite : &opponentPokemonSprite;
                    subjectSprite->setColor(sf::Color::White);
                    subjectSprite->setPosition((currentEvent.subjectPokemon == currentPlayerPokemon) ? playerPokemonOriginalPos : opponentPokemonOriginalPos);
                }
                break;
            case BattleEvent::Type::AnimateFaint:
                if (currentEvent.subjectPokemon) {
                    sf::Sprite* subjectSprite = (currentEvent.subjectPokemon == currentPlayerPokemon) ? &playerPokemonSprite : &opponentPokemonSprite;
                    subjectSprite->setPosition((currentEvent.subjectPokemon == currentPlayerPokemon) ? playerPokemonOriginalPos : opponentPokemonOriginalPos);
                }
                break;
            case BattleEvent::Type::AnimateDamage:
                if (currentEvent.targetPokemon) {
                    sf::Sprite* targetSprite = (currentEvent.targetPokemon == currentPlayerPokemon) ? &playerPokemonSprite : &opponentPokemonSprite;
                    targetSprite->setColor(sf::Color::White);
                }
                break;
            default:
                break;
            }
        }
        return;
    }

    if (!eventQueue.empty()) {
        currentEvent = eventQueue.front();
        eventQueue.pop();
        isEventProcessing = true;
        eventClock.restart();

        switch (currentEvent.type) {
        case BattleEvent::Type::ShowMessage: messageText.setString(currentEvent.message); break;
        case BattleEvent::Type::AnimateHP:
            if (currentEvent.targetPokemon == currentPlayerPokemon) { playerTargetHP = static_cast<float>(currentEvent.hpAfterDamage); }
            else { opponentTargetHP = static_cast<float>(currentEvent.hpAfterDamage); }
            break;
        case BattleEvent::Type::ExecuteMove:
            executeMove(currentEvent.subjectPokemon, currentEvent.targetPokemon, currentEvent.move_ptr);
            break;
        case BattleEvent::Type::OpponentSwitch:
            opponentPokemonSprite.setColor(sf::Color::Transparent);
            for (size_t i = 0; i < opponentTeam.size(); ++i) {
                if (opponentTeamHP[i] > 0) {
                    currentOpponentPokemonIndex = i;
                    currentOpponentPokemon = &opponentTeam[i];
                    loadPokemonAssets();
                    updateUIForNewPokemon();
                    eventQueue.push({ BattleEvent::Type::ShowMessage, "Opponent sent out " + currentOpponentPokemon->name + "!", nullptr, nullptr, 0, 0, 1.0f });
                    eventQueue.push({ BattleEvent::Type::AnimateSwitchIn, "", currentOpponentPokemon, nullptr, 0, 0, 1.5f });
                    break;
                }
            }
            break;
        case BattleEvent::Type::ExecutePlayerSwitch: {
            bool wasForcedSwitch = (currentPhase == BattlePhase::FaintedSwitch);
            playerPokemonSprite.setColor(sf::Color::Transparent);
            currentPlayerPokemonIndex = currentEvent.switchInIndex;
            currentPlayerPokemon = &playerTeam[currentPlayerPokemonIndex];
            loadPokemonAssets();
            updateUIForNewPokemon();

            eventQueue.push({ BattleEvent::Type::ShowMessage, "Go, " + currentPlayerPokemon->name + "!", nullptr, nullptr, 0, 0, 1.0f });
            eventQueue.push({ BattleEvent::Type::AnimateSwitchIn, "", currentPlayerPokemon, nullptr, 0, 0, 1.5f });

            if (!wasForcedSwitch) {
                int opponentAction = opponentAI->chooseAction(*currentOpponentPokemon, *currentPlayerPokemon, *game_ptr);
                const Attack* opponentMove = opponentTeam[currentOpponentPokemonIndex].attacks[opponentAction].get();
                eventQueue.push({ BattleEvent::Type::ExecuteMove, "", currentOpponentPokemon, currentPlayerPokemon, 0, 0, 0.0f, opponentMove });
                eventQueue.push({ BattleEvent::Type::EndOfTurnEffects, "", nullptr, nullptr, 0, 0, 0.0f });
            }
            break;
        }
        case BattleEvent::Type::EndOfTurnEffects:
            handleEndOfTurn();
            if (currentPhase != BattlePhase::FaintedSwitch) {
                currentPhase = BattlePhase::EndOfTurn;
            }
            break;
        case BattleEvent::Type::BattleFinished:
            result = isTeamWiped(playerTeamHP) ? BattleResult::OpponentWon : BattleResult::PlayerWon;
            eventQueue.push({ BattleEvent::Type::ShowMessage, (result == BattleResult::PlayerWon ? "You won!" : "You lost..."), nullptr, nullptr, 0, 0, 999.f });
            break;
        default: break;
        }
    }
    else {
        if (currentPhase == BattlePhase::FaintedSwitch) {
            handleFaintedPokemonSwitch();
        }
        else if (currentPhase == BattlePhase::EndOfTurn) {
            if (result == BattleResult::Ongoing) {
                turnCount++;
                updateTurnCounterText();
                currentPhase = BattlePhase::ActionSelection;
                choiceState = PlayerChoiceState::Root;
                updateActionMenu();
                messageText.setString("What will " + currentPlayerPokemon->name + " do?");
            }
            else {
                currentPhase = BattlePhase::BattleOver;
            }
        }
    }
}

void Battle::beginTurn() {
    currentPhase = BattlePhase::TurnExecution;
    opponentActionChoice = opponentAI->chooseAction(*currentOpponentPokemon, *currentPlayerPokemon, *game_ptr);
    Attack* playerMove = currentPlayerPokemon->attacks[playerActionChoice].get();
    Attack* opponentMove = currentOpponentPokemon->attacks[opponentActionChoice].get();

    if (playerMove->priority > opponentMove->priority || (playerMove->priority == opponentMove->priority && currentPlayerPokemon->speed >= currentOpponentPokemon->speed)) {
        eventQueue.push({ BattleEvent::Type::ExecuteMove, "", currentPlayerPokemon, currentOpponentPokemon, 0, 0, 0.0f, playerMove });
        eventQueue.push({ BattleEvent::Type::ExecuteMove, "", currentOpponentPokemon, currentPlayerPokemon, 0, 0, 0.0f, opponentMove });
    }
    else {
        eventQueue.push({ BattleEvent::Type::ExecuteMove, "", currentOpponentPokemon, currentPlayerPokemon, 0, 0, 0.0f, opponentMove });
        eventQueue.push({ BattleEvent::Type::ExecuteMove, "", currentPlayerPokemon, currentOpponentPokemon, 0, 0, 0.0f, playerMove });
    }
    eventQueue.push({ BattleEvent::Type::EndOfTurnEffects, "", nullptr, nullptr, 0, 0, 0.0f });
}

void Battle::handleEndOfTurn() {
    if (result != BattleResult::Ongoing) return;

    // Obs³uga statusu Pokemona gracza
    if (playerTeamHP[currentPlayerPokemonIndex] > 0) {
        switch (currentPlayerPokemon->getStatus()) {
        case StatusCondition::Poisoned: {
            eventQueue.push({ BattleEvent::Type::ShowMessage, currentPlayerPokemon->name + " is hurt by poison!", nullptr, nullptr, 0, 0, 1.0f });
            reportDamage(currentPlayerPokemon, 10, false, 1.0f);
            break;
        }
        case StatusCondition::Burned: {
            eventQueue.push({ BattleEvent::Type::ShowMessage, currentPlayerPokemon->name + " is hurt by its burn!", nullptr, nullptr, 0, 0, 1.0f });
            reportDamage(currentPlayerPokemon, 8, false, 1.0f);
            break;
        }
        default:
            break;
        }
    }

    // Obs³uga statusu Pokemona przeciwnika
    if (opponentTeamHP[currentOpponentPokemonIndex] > 0) {
        switch (currentOpponentPokemon->getStatus()) {
        case StatusCondition::Poisoned: {
            eventQueue.push({ BattleEvent::Type::ShowMessage, currentOpponentPokemon->name + " is hurt by poison!", nullptr, nullptr, 0, 0, 1.0f });
            reportDamage(currentOpponentPokemon, 10, false, 1.0f);
            break;
        }
        case StatusCondition::Burned: {
            eventQueue.push({ BattleEvent::Type::ShowMessage, currentOpponentPokemon->name + " is hurt by its burn!", nullptr, nullptr, 0, 0, 1.0f });
            reportDamage(currentOpponentPokemon, 8, false, 1.0f);
            break;
        }
        default:
            break;
        }
    }
}

void Battle::handleFaintedPokemon() {
    if (playerTeamHP[currentPlayerPokemonIndex] <= 0) {
        std::queue<BattleEvent> emptyQueue;
        eventQueue.swap(emptyQueue);
        eventQueue.push({ BattleEvent::Type::ShowMessage, currentPlayerPokemon->name + " fainted!", nullptr, nullptr, 0, 0, 1.5f });
        eventQueue.push({ BattleEvent::Type::AnimateFaint, "", currentPlayerPokemon, nullptr, 0, 0, 1.5f });
        if (isTeamWiped(playerTeamHP)) {
            eventQueue.push({ BattleEvent::Type::BattleFinished, "", nullptr, nullptr, 0, 0, 0.0f });
        }
        else {
            currentPhase = BattlePhase::FaintedSwitch;
        }
    }
    else if (opponentTeamHP[currentOpponentPokemonIndex] <= 0) {
        std::queue<BattleEvent> emptyQueue;
        eventQueue.swap(emptyQueue);
        eventQueue.push({ BattleEvent::Type::ShowMessage, currentOpponentPokemon->name + " fainted!", nullptr, nullptr, 0, 0, 1.5f });
        eventQueue.push({ BattleEvent::Type::AnimateFaint, "", currentOpponentPokemon, nullptr, 0, 0, 1.5f });
        if (isTeamWiped(opponentTeamHP)) {
            eventQueue.push({ BattleEvent::Type::BattleFinished, "", nullptr, nullptr, 0, 0, 0.0f });
        }
        else {
            eventQueue.push({ BattleEvent::Type::OpponentSwitch, "", nullptr, nullptr, 0, 0, 0.0f });
            eventQueue.push({ BattleEvent::Type::EndOfTurnEffects, "", nullptr, nullptr, 0, 0, 0.0f });
        }
    }
}

void Battle::handleFaintedPokemonSwitch() {
    if (playerTeamHP[currentPlayerPokemonIndex] <= 0) {
        choiceState = PlayerChoiceState::MustSwitch;
        updateActionMenu();
        currentPhase = BattlePhase::ActionSelection;
    }
}

void Battle::executeSwitchPokemon(size_t teamIndex) {
    bool wasForcedSwitch = (choiceState == PlayerChoiceState::MustSwitch);
    choiceState = PlayerChoiceState::Paused;
    updateActionMenu();

    if (!wasForcedSwitch) {
        currentPhase = BattlePhase::TurnExecution;
        eventQueue.push({ BattleEvent::Type::ShowMessage, "Come back, " + currentPlayerPokemon->name + "!", nullptr, nullptr, 0, 0, 1.0f });
        eventQueue.push({ BattleEvent::Type::AnimateFaint, "", currentPlayerPokemon, nullptr, 0, 0, 1.5f });
    }

    BattleEvent switchEvent;
    switchEvent.type = BattleEvent::Type::ExecutePlayerSwitch;
    switchEvent.switchInIndex = teamIndex;
    switchEvent.duration = 0.0f;
    eventQueue.push(switchEvent);

    if (!wasForcedSwitch) {
        int opponentAction = opponentAI->chooseAction(*currentOpponentPokemon, playerTeam[teamIndex], *game_ptr);
        const Attack* opponentMove = opponentTeam[currentOpponentPokemonIndex].attacks[opponentAction].get();
        eventQueue.push({ BattleEvent::Type::ExecuteMove, "", currentOpponentPokemon, &playerTeam[teamIndex], 0, 0, 0.0f, opponentMove });
        eventQueue.push({ BattleEvent::Type::EndOfTurnEffects, "", nullptr, nullptr, 0, 0, 0.0f });
    }
}

void Battle::updateActionMenu() {
    actionButtons.clear();
    selectedMenuIndex = 0;
    if (choiceState == PlayerChoiceState::Paused) { return; }

    sf::Vector2f boxPos = actionBox.getPosition();
    sf::Vector2f boxSize = actionBox.getSize();
    float margin = 10.f;

    if (choiceState == PlayerChoiceState::Root) {
        float buttonWidth = (boxSize.x - 3 * margin) / 2.f;
        float buttonHeight = (boxSize.y - 3 * margin) / 2.f;
        actionButtons.emplace_back(sf::Vector2f(buttonWidth, buttonHeight), sf::Vector2f(boxPos.x + margin, boxPos.y + margin), "FIGHT", font, 20);
        actionButtons.emplace_back(sf::Vector2f(buttonWidth, buttonHeight), sf::Vector2f(boxPos.x + 2 * margin + buttonWidth, boxPos.y + margin), "POKEMON", font, 20);
        actionButtons.emplace_back(sf::Vector2f(buttonWidth, buttonHeight), sf::Vector2f(boxPos.x + margin, boxPos.y + 2 * margin + buttonHeight), "FORFEIT", font, 20);
    }
    else if (choiceState == PlayerChoiceState::SelectAttack) {
        messageText.setString("Select a move.");
        float buttonWidth = (boxSize.x - 3 * margin) / 2.f;
        float buttonHeight = (boxSize.y - 3 * margin) / 2.f;
        for (size_t i = 0; i < currentPlayerPokemon->attacks.size(); ++i) {
            float x = boxPos.x + margin + (i % 2) * (buttonWidth + margin);
            float y = boxPos.y + margin + (i / 2) * (buttonHeight + margin);
            actionButtons.emplace_back(sf::Vector2f(buttonWidth, buttonHeight), sf::Vector2f(x, y), currentPlayerPokemon->attacks[i]->name, font, 14);
            actionButtons.back().setBackgroundColor(typeToColor(currentPlayerPokemon->attacks[i]->type));
        }
    }
    else if (choiceState == PlayerChoiceState::SelectPokemon || choiceState == PlayerChoiceState::MustSwitch) {
        messageText.setString("Choose a Pokemon to switch to.");
        float buttonWidth = (boxSize.x - 3 * margin) / 2.f;
        float buttonHeight = (boxSize.y - 4 * margin) / 3.f;
        for (size_t i = 0; i < playerTeam.size(); ++i) {
            float x = boxPos.x + margin + (i % 2) * (buttonWidth + margin);
            float y = boxPos.y + margin + (i / 2) * (buttonHeight + margin);
            std::string buttonText = playerTeam[i].name + "\n(" + std::to_string(playerTeamHP[i]) + "/100)";
            actionButtons.emplace_back(sf::Vector2f(buttonWidth, buttonHeight), sf::Vector2f(x, y), buttonText, font, 12);
            if (playerTeamHP[i] <= 0 || i == currentPlayerPokemonIndex) {
                actionButtons.back().setFillColor(sf::Color(100, 100, 100));
                actionButtons.back().setTextColor(sf::Color(180, 180, 180));
            }
        }
    }
}

void Battle::updateHPBars(sf::Time deltaTime) {
    isAnimatingHP = false;
    float step = 50.0f * deltaTime.asSeconds();

    if (std::abs(playerDisplayedHP - playerTargetHP) > 0.1f) {
        isAnimatingHP = true;
        playerDisplayedHP = (playerDisplayedHP > playerTargetHP) ? std::max(playerTargetHP, playerDisplayedHP - step) : std::min(playerTargetHP, playerDisplayedHP + step);
    }

    if (std::abs(opponentDisplayedHP - opponentTargetHP) > 0.1f) {
        isAnimatingHP = true;
        opponentDisplayedHP = (opponentDisplayedHP > opponentTargetHP) ? std::max(opponentTargetHP, opponentDisplayedHP - step) : std::min(opponentTargetHP, opponentDisplayedHP + step);
    }

    float hpBarInnerWidth = 280.f;
    float playerHPRatio = playerDisplayedHP / 100.f;
    playerHPBarFront.setSize({ hpBarInnerWidth * playerHPRatio, 20.f });
    if (playerHPRatio > 0.5f) playerHPBarFront.setFillColor(sf::Color::Green);
    else if (playerHPRatio > 0.2f) playerHPBarFront.setFillColor(sf::Color::Yellow);
    else playerHPBarFront.setFillColor(sf::Color::Red);

    playerPokemonHPText.setString(std::to_string(static_cast<int>(playerTargetHP)) + " / 100");
    sf::FloatRect textBoundsPlayer = playerPokemonHPText.getLocalBounds();
    playerPokemonHPText.setOrigin(textBoundsPlayer.left + textBoundsPlayer.width, textBoundsPlayer.top);
    playerPokemonHPText.setPosition(playerHPBarBack.getPosition().x + 390, playerHPBarBack.getPosition().y + 48);

    float opponentHPRatio = opponentDisplayedHP / 100.f;
    opponentHPBarFront.setSize({ hpBarInnerWidth, 20.f });
    opponentHPBarFront.setScale({ opponentHPRatio, 1.f });
    if (opponentHPRatio > 0.5f) opponentHPBarFront.setFillColor(sf::Color::Green);
    else if (opponentHPRatio > 0.2f) opponentHPBarFront.setFillColor(sf::Color::Yellow);
    else opponentHPBarFront.setFillColor(sf::Color::Red);

    opponentPokemonHPText.setString(std::to_string(static_cast<int>(opponentTargetHP)) + " / 100");
    sf::FloatRect textBoundsOpponent = opponentPokemonHPText.getLocalBounds();
    opponentPokemonHPText.setOrigin(textBoundsOpponent.left + textBoundsOpponent.width, textBoundsOpponent.top);
    opponentPokemonHPText.setPosition(opponentHPBarBack.getPosition().x + 390, opponentHPBarBack.getPosition().y + 48);
}

Battle::BattleResult Battle::getResult() const { return result; }

bool Battle::isTeamWiped(const std::vector<int>& teamHP) const { return std::accumulate(teamHP.begin(), teamHP.end(), 0) <= 0; }

void Battle::updateTurnCounterText() {
    turnCountText.setString("Turn: " + std::to_string(turnCount));
    sf::FloatRect textBounds = turnCountText.getGlobalBounds();
    turnCountText.setPosition(windowWidth - textBounds.width - 25.f, 20.f);
}

void Battle::setupUI() {
    float bottomPanelHeight = 160.f;
    float margin = 15.f;

    messageBox.setSize({ 740.f, bottomPanelHeight });
    messageBox.setPosition({ margin, (float)windowHeight - bottomPanelHeight - margin });
    messageBox.setFillColor(sf::Color(240, 240, 240));
    messageBox.setOutlineColor(sf::Color::Black);
    messageBox.setOutlineThickness(3.f);

    messageText.setFont(font);
    messageText.setCharacterSize(28);
    messageText.setFillColor(sf::Color::Black);
    messageText.setPosition(messageBox.getPosition() + sf::Vector2f(30, 20));

    float actionBoxWidth = (float)windowWidth - messageBox.getSize().x - 3 * margin;
    actionBox.setSize({ actionBoxWidth, bottomPanelHeight });
    actionBox.setPosition({ messageBox.getPosition().x + messageBox.getSize().x + margin, messageBox.getPosition().y });
    actionBox.setFillColor(sf::Color(220, 220, 220));
    actionBox.setOutlineColor(sf::Color::Black);
    actionBox.setOutlineThickness(3.f);

    float hpBarWidth = 400.f;
    float hpBarHeight = 80.f;
    opponentHPBarBack.setSize({ hpBarWidth, hpBarHeight });
    opponentHPBarBack.setPosition({ 50, 50 });
    opponentHPBarBack.setFillColor(sf::Color(240, 240, 240, 230));
    opponentHPBarBack.setOutlineColor(sf::Color::Black);
    opponentHPBarBack.setOutlineThickness(2.f);

    opponentPokemonName.setFont(font);
    opponentPokemonName.setCharacterSize(26);
    opponentPokemonName.setFillColor(sf::Color::Black);
    opponentPokemonName.setPosition(opponentHPBarBack.getPosition() + sf::Vector2f(15, 8));

    opponentPokemonHPText.setFont(font);
    opponentPokemonHPText.setCharacterSize(20);
    opponentPokemonHPText.setFillColor(sf::Color::Black);

    opponentHPBarFront.setPosition(opponentHPBarBack.getPosition() + sf::Vector2f(10, 45));

    playerHPBarBack.setSize({ hpBarWidth, hpBarHeight });
    playerHPBarBack.setPosition({ (float)windowWidth - hpBarWidth - 50, (float)windowHeight - bottomPanelHeight - hpBarHeight - 30 });
    playerHPBarBack.setFillColor(sf::Color(240, 240, 240, 230));
    playerHPBarBack.setOutlineColor(sf::Color::Black);
    playerHPBarBack.setOutlineThickness(2.f);

    playerPokemonName.setFont(font);
    playerPokemonName.setCharacterSize(26);
    playerPokemonName.setFillColor(sf::Color::Black);
    playerPokemonName.setPosition(playerHPBarBack.getPosition() + sf::Vector2f(15, 8));

    playerPokemonHPText.setFont(font);
    playerPokemonHPText.setCharacterSize(20);
    playerPokemonHPText.setFillColor(sf::Color::Black);

    playerHPBarFront.setPosition(playerHPBarBack.getPosition() + sf::Vector2f(110, 45));

    turnCountText.setFont(font);
    turnCountText.setCharacterSize(24);
    turnCountText.setFillColor(sf::Color::White);
    updateTurnCounterText();
}

void Battle::loadPokemonAssets() {
    if (!playerPokemonTexture.loadFromFile(currentPlayerPokemon->iconBattleBack)) { std::cerr << "Blad ladowania sprite gracza: " << currentPlayerPokemon->iconBattleBack << std::endl; }
    playerPokemonSprite.setTexture(playerPokemonTexture, true);
    playerPokemonSprite.setScale(3.5f, 3.5f);
    playerPokemonSprite.setPosition(150.f, (float)windowHeight - 160.f - playerPokemonSprite.getGlobalBounds().height + 50.f);

    if (!opponentPokemonTexture.loadFromFile(currentOpponentPokemon->iconBattleFront)) { std::cerr << "Blad ladowania sprite przeciwnika: " << currentOpponentPokemon->iconBattleFront << std::endl; }
    opponentPokemonSprite.setTexture(opponentPokemonTexture, true);
    opponentPokemonSprite.setScale(3.f, 3.f);
    opponentPokemonSprite.setPosition((float)windowWidth - 450.f, 50.f);
}

void Battle::updateUIForNewPokemon() {
    opponentPokemonName.setString(currentOpponentPokemon->name);
    playerPokemonName.setString(currentPlayerPokemon->name);
    playerTargetHP = static_cast<float>(playerTeamHP[currentPlayerPokemonIndex]);
    opponentTargetHP = static_cast<float>(opponentTeamHP[currentOpponentPokemonIndex]);
    playerDisplayedHP = playerTargetHP;
    opponentDisplayedHP = opponentTargetHP;
    updateHPBars(sf::Time::Zero);
    updateTurnCounterText();
    updateActionMenu();
}

void Battle::draw(sf::RenderWindow& window) {
    window.draw(backgroundSprite);
    window.draw(opponentPokemonSprite);
    window.draw(playerPokemonSprite);

    window.draw(messageBox);
    window.draw(actionBox);
    window.draw(playerHPBarBack);
    window.draw(playerHPBarFront);
    window.draw(opponentHPBarBack);
    window.draw(opponentHPBarFront);
    window.draw(playerPokemonName);
    window.draw(playerPokemonHPText);
    window.draw(opponentPokemonName);
    window.draw(opponentPokemonHPText);
    window.draw(turnCountText);
    window.draw(messageText);

    if (currentPhase == BattlePhase::ActionSelection && eventQueue.empty() && !isEventProcessing) {
        for (auto& button : actionButtons) {
            button.draw(window);
        }
    }
}