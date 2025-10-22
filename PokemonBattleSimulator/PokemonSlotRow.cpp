#include "PokemonSlotRow.h"

// Konstruktor tworzy okreœlon¹ liczbê slotów i ustawia ich pozycjê w rzêdzie
PokemonSlotRow::PokemonSlotRow(int slotCount, float windowWidth, float yPosition) {
    // Tworzymy jednokolorow¹ teksturê do wype³niania pustych slotów
    sf::Image emptyImage;
    emptyImage.create(100, 100, sf::Color(50, 50, 50)); // rozmiar 100x100, kolor ciemnoszary
    emptyTexture.loadFromImage(emptyImage);

    float slotWidth = 100.f;
    float slotHeight = 100.f;
    float spacing = 20.f;

    // Obliczamy ³¹czn¹ szerokoœæ wszystkich slotów razem z odstêpami
    float totalWidth = slotCount * slotWidth + (slotCount - 1) * spacing;
    // Pozycjonujemy pierwszy slot tak, by ca³y rz¹d by³ wyœrodkowany
    float startX = (windowWidth - totalWidth) / 2.f;

    // Inicjalizacja poszczególnych slotów
    for (int i = 0; i < slotCount; ++i) {
        PokemonSlot slot;

        // Ramka slotu
        slot.frame.setSize({ slotWidth, slotHeight });
        slot.frame.setPosition({ startX + i * (slotWidth + spacing), yPosition });
        slot.frame.setFillColor(sf::Color::Transparent); // Przezroczyste t³o ramki
        slot.frame.setOutlineColor(sf::Color::White);   // Bia³a ramka
        slot.frame.setOutlineThickness(2.f);

        // Prostok¹t wype³niony kolorem dla pustych slotów
        slot.colorFill.setSize({ slotWidth, slotHeight });
        slot.colorFill.setPosition(slot.frame.getPosition());
        slot.colorFill.setFillColor(sf::Color(50, 50, 50)); // domyœlny kolor

        slots.push_back(slot);
    }
}

// Ustawia teksturê Pokémona w danym slocie i centruje sprite w ramce
void PokemonSlotRow::setPokemonTexture(int index, const sf::Texture& texture) {
    if (index < 0 || index >= static_cast<int>(slots.size())) return;

    auto& slot = slots[index];
    slot.sprite.setTexture(texture);
    slot.sprite.setScale(0.5f, 0.5f); // Skalowanie sprite'a (dostosuj do potrzeb)

    // Wyœrodkowanie sprite'a w ramce slotu
    sf::FloatRect spriteBounds = slot.sprite.getGlobalBounds();
    sf::Vector2f framePos = slot.frame.getPosition();
    sf::Vector2f frameSize = slot.frame.getSize();

    slot.sprite.setPosition(
        framePos.x + (frameSize.x - spriteBounds.width) / 2.f,
        framePos.y + (frameSize.y - spriteBounds.height) / 2.f
    );

    // Aktualizacja statusu slotu
    slot.hasTexture = true;
    slot.isEmpty = false;
    slot.colorFill.setFillColor(sf::Color::Transparent); // Ukrywa kolorowe wype³nienie
}

// Rysuje wszystkie sloty: ramki, sprite'y i kolorowe wype³nienia (jeœli slot jest pusty)
void PokemonSlotRow::draw(sf::RenderWindow& window) {
    for (const auto& slot : slots) {
        window.draw(slot.frame);
        if (slot.hasTexture) {
            window.draw(slot.sprite);
        }
        else if (slot.isEmpty) {
            window.draw(slot.colorFill);
        }
    }
}

// Czyœci teksturê w wybranym slocie, oznacza slot jako pusty i pokazuje wype³nienie kolorem
void PokemonSlotRow::clearSlotTexture(int index) {
    if (index >= 0 && index < static_cast<int>(slots.size())) {
        auto& slot = slots[index];
        slot.sprite.setTexture(sf::Texture());  // Usuñ teksturê
        slot.hasTexture = false;
        slot.isEmpty = true;
        slot.colorFill.setFillColor(sf::Color(50, 50, 50)); // Przywróæ kolor wype³nienia
    }
}

// Zwraca indeks Pokémona przypisanego do slotu (na razie po prostu zwraca slot, wymaga rozbudowy jeœli mapowanie jest bardziej z³o¿one)
int PokemonSlotRow::getPokemonIndex(int slot) const {
    return slot;
}
