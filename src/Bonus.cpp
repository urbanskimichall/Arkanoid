#include "Bonus.h"

Bonus::Bonus(float x, float y, std::unique_ptr<BonusEffect> eff, sf::Color color)
    : effect(std::move(eff)) {
    shape.setSize({20.f, 20.f});
    shape.setFillColor(color);
    shape.setPosition(x, y);
}

void Bonus::update(sf::Time dt) {
    shape.move(0.f, speed * dt.asSeconds());
}

void Bonus::draw(sf::RenderTarget& target) const {
    target.draw(shape);
}

sf::FloatRect Bonus::getBounds() const {
    return shape.getGlobalBounds();
}

std::unique_ptr<BonusEffect> Bonus::takeEffect() {
    return std::move(effect);
}
