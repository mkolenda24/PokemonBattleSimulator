#pragma once
#include <SFML/Graphics.hpp>
#include <vector>

// Klasa reprezentuj¹ca rz¹d slotów na Pokemony w UI
class PokemonSlotRow {
public:
    // Konstruktor tworzy okreœlon¹ liczbê slotów i ustawia ich pozycjê w oknie
    PokemonSlotRow(int slotCount, float windowWidth, float yPosition);

    // Ustawia teksturê Pokémona w okreœlonym slocie
    void setPokemonTexture(int index, const sf::Texture& texture);

    // Rysuje wszystkie sloty wraz z ich zawartoœci¹ na podanym oknie
    void draw(sf::RenderWindow& window);

    // Czyœci teksturê danego slotu (usuwa Pokémona z widoku)
    void clearSlotTexture(int index);

    // Zwraca indeks Pokémona przypisanego do danego slotu (lub -1, jeœli pusty)
    int getPokemonIndex(int slot) const;

private:

    // Struktura reprezentuj¹ca pojedynczy slot na Pokémona
    struct PokemonSlot {
        sf::RectangleShape frame;      // Ramka slotu (obramowanie)
        sf::Sprite sprite;             // Sprite wyœwietlaj¹cy teksturê Pokémona
        sf::RectangleShape colorFill; // Prostok¹t wype³niony kolorem pod sprite'm
        bool hasTexture = false;       // Informacja, czy slot ma przypisan¹ teksturê
        bool isEmpty = true;           // Informacja, czy slot jest pusty (bez Pokémona)
        int pokemonIndex = -1;         // Indeks Pokémona przypisanego do slotu (-1 jeœli pusty)
    };

    std::vector<PokemonSlot> slots;  // Wektor wszystkich slotów w rzêdzie
    sf::Texture emptyTexture;         // Tekstura wype³niona kolorem (np. dla pustych slotów)
};
