#include "Pokemon.h"

// Konstruktor - inicjalizuje Pokémona podanymi wartoœciami
Pokemon::Pokemon(const std::string& n, PokemonType t, int s, const std::string& sel, const std::string& front, const std::string& back)
    : name(n), type(t), speed(s), iconSelection(sel), iconBattleFront(front), iconBattleBack(back) {
}

// Konstruktor kopiuj¹cy - wykonuje g³êbok¹ kopiê obiektu
Pokemon::Pokemon(const Pokemon& other)
    : name(other.name),
    type(other.type),
    speed(other.speed),
    iconSelection(other.iconSelection),
    iconBattleFront(other.iconBattleFront),
    iconBattleBack(other.iconBattleBack)
{
    // Rezerwujemy miejsce w wektorze na ataki na podstawie wielkoœci ataków z obiektu Ÿród³owego
    attacks.reserve(other.attacks.size());

    // Kopiujemy ka¿dy atak tworz¹c jego klon (deep copy)
    for (const auto& attack_ptr : other.attacks) {
        attacks.push_back(attack_ptr->clone());  // clone() zwraca unikalny wskaŸnik do nowej kopii ataku
    }
}

// Operator przypisania kopiuj¹cego - tak¿e wykonuje deep copy
Pokemon& Pokemon::operator=(const Pokemon& other) {
    if (this == &other) {
        // Sprawdzamy przypisanie do samego siebie, wtedy nic nie robimy
        return *this;
    }

    // Kopiujemy pola proste
    name = other.name;
    type = other.type;
    speed = other.speed;
    iconSelection = other.iconSelection;
    iconBattleFront = other.iconBattleFront;
    iconBattleBack = other.iconBattleBack;

    // Czyœcimy aktualny wektor ataków, by potem wype³niæ go now¹ kopi¹
    attacks.clear();
    attacks.reserve(other.attacks.size());

    // Klonujemy ka¿dy atak z obiektu Ÿród³owego i dodajemy do wektora
    for (const auto& attack_ptr : other.attacks) {
        attacks.push_back(attack_ptr->clone());
    }
    return *this;
}

// Metoda do dodawania nowego ataku do Pokémona
void Pokemon::addAttack(std::unique_ptr<Attack> attack) {
    // Przenosimy w³asnoœæ wskaŸnika do wektora ataków (unique_ptr)
    attacks.push_back(std::move(attack));
}
