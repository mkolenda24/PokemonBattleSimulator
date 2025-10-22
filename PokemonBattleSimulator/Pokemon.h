#pragma once
#include <string>
#include <vector>
#include <memory>
#include "Attack.h"  

// Klasa reprezentuj¹ca Pokémona w grze
class Pokemon {
public:
    std::string name;           // Nazwa Pokémona
    PokemonType type;           // Typ Pokémona (np. wodny, ognisty)
    int speed;                  // Prêdkoœæ - u¿ywana w walce do okreœlenia kolejnoœci ruchów

    // Œcie¿ki do ikon graficznych reprezentuj¹cych Pokémona w ró¿nych kontekstach UI
    std::string iconSelection;    // Ikona na ekranie wyboru
    std::string iconBattleFront;  // Ikona widoczna podczas walki z przodu
    std::string iconBattleBack;   // Ikona widoczna podczas walki z ty³u

    // Wektor unikalnych wskaŸników do ataków, które mo¿e wykonywaæ ten Pokémon
    std::vector<std::unique_ptr<Attack>> attacks;

    // Aktualny status Pokémona (np. parali¿, sen, zatrucie), domyœlnie brak statusu
    StatusCondition status = StatusCondition::None; // Poprawka: Przywrócone

    // Konstruktor klasy - inicjalizuje Pokémona z podanymi parametrami
    Pokemon(const std::string& n, PokemonType t, int s,
        const std::string& sel, const std::string& front, const std::string& back);

    // Konstruktor kopiuj¹cy (deep copy) - tworzy nowego Pokémona jako kopiê istniej¹cego
    Pokemon(const Pokemon& other);

    // Operator przypisania kopiuj¹cego (deep copy)
    Pokemon& operator=(const Pokemon& other);

    // Konstruktor i operator przenosz¹cy domyœlne - optymalizacja przenoszenia zasobów
    Pokemon(Pokemon&& other) noexcept = default;
    Pokemon& operator=(Pokemon&& other) noexcept = default;

    // Dodaje nowy atak do wektora ataków Pokémona, przenosz¹c w³asnoœæ wskaŸnika
    void addAttack(std::unique_ptr<Attack> attack);

    // Pobiera aktualny status Pokémona
    StatusCondition getStatus() const { return status; }

    // Ustawia nowy status Pokémona
    void setStatus(StatusCondition newStatus) { status = newStatus; }
};
