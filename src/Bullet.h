#ifndef BULLET_H
#define BULLET_H

#include <SFML/Graphics.hpp>

class Bullet {
    sf::RectangleShape shape;
    float speedY;

public:
    Bullet(float x, float y, float speedY);

    void update(sf::Time dt);
    void draw(sf::RenderTarget& target) const;
    sf::FloatRect getBounds() const;
};

#endif // BULLET_H
