#ifndef PLATFORM_H
#define PLATFORM_H

#include <SFML/Graphics.hpp>

class Platform {
public:
    Platform(float x, float y, float width, float height);

    void move(float dx, sf::Time deltaTime);
    void draw(sf::RenderTarget& target);

    sf::FloatRect getBounds() const;
    const sf::RectangleShape& getShape() const { return shape; }
    float getWidth() const { return shape.getSize().x; }
    void  setSize(float newWidth);

    void enableShooting(bool enabled) { shootingEnabled = enabled; }
    bool isShootingEnabled() const { return shootingEnabled; }

    sf::Vector2f getPosition() const { return shape.getPosition(); }
    sf::Vector2f getSize() const { return shape.getSize(); }

    void setWorldWidth(float w) { worldWidth = w; }

private:
    sf::RectangleShape shape;
    float speed;
    bool shootingEnabled = false;
    sf::RectangleShape gun;
    float worldWidth = 800.f;
};

#endif // PLATFORM_H