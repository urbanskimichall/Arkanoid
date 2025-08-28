#include "Platform.h"

Platform::Platform(float x, float y, float width, float height)
    : speed(400.f)
{
    shape.setSize({width, height});
    shape.setPosition(x, y);
    shape.setFillColor(sf::Color::Blue);

    gun.setSize({10.f, 20.f});
    gun.setFillColor(sf::Color::Red);
}

void Platform::move(float dx, sf::Time deltaTime) {
    shape.move(dx * speed * deltaTime.asSeconds(), 0.f);

    if (shape.getPosition().x < 0.f) {
        shape.setPosition(0.f, shape.getPosition().y);
    }
    if (shape.getPosition().x + shape.getSize().x > worldWidth) {
        shape.setPosition(worldWidth - shape.getSize().x, shape.getPosition().y);
    }
}

void Platform::draw(sf::RenderTarget& target) {
    target.draw(shape);

    if (shootingEnabled) {

        const float x = shape.getPosition().x;
        const float y = shape.getPosition().y;
        const float w = shape.getSize().x;

        gun.setPosition(x + w / 2.f - gun.getSize().x / 2.f,
                        y - gun.getSize().y);

        target.draw(gun);
    }
}

sf::FloatRect Platform::getBounds() const {
    return shape.getGlobalBounds();
}

void Platform::setSize(float newWidth) {
    shape.setSize({newWidth, shape.getSize().y});

    if (shape.getPosition().x + shape.getSize().x > worldWidth) {
        shape.setPosition(worldWidth - shape.getSize().x, shape.getPosition().y);
    }
}

