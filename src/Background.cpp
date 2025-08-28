#include "Background.h"
#include "ResourceManager.h"

Background::Background(const std::string& filename, const sf::RenderWindow& window) {
    auto& tex = ResourceManager::getInstance().getTexture(filename);
    sprite.setTexture(tex);

    float scaleX = static_cast<float>(window.getSize().x) / tex.getSize().x;
    float scaleY = static_cast<float>(window.getSize().y) / tex.getSize().y;
    sprite.setScale(scaleX, scaleY);
}

void Background::draw(sf::RenderWindow& window) {
    window.draw(sprite);
}
