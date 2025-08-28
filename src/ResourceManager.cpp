#include "ResourceManager.h"
#include <stdexcept>

ResourceManager& ResourceManager::getInstance() {
    static ResourceManager instance;
    return instance;
}

sf::Texture& ResourceManager::getTexture(const std::string& filename) {
    auto it = textures.find(filename);
    if (it != textures.end()) {
        return *it->second;
    }
    auto texture = std::make_unique<sf::Texture>();
    if (!texture->loadFromFile(filename)) {
        throw std::runtime_error("Nie udalo sie zaladowac tekstury: " + filename);
    }
    auto& ref = *texture;
    textures[filename] = std::move(texture);
    return ref;
}

sf::Font& ResourceManager::getFont(const std::string& filename) {
    auto it = fonts.find(filename);
    if (it != fonts.end()) {
        return *it->second;
    }
    auto font = std::make_unique<sf::Font>();
    if (!font->loadFromFile(filename)) {
        throw std::runtime_error("Nie udalo sie zaladowac czcionki: " + filename);
    }
    auto& ref = *font;
    fonts[filename] = std::move(font);
    return ref;
}
