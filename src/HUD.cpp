#include "HUD.h"
#include "ResourceManager.h"

HUD::HUD() {
    auto& font = ResourceManager::getInstance().getFont("assets/Fonts/Raleway-Black.ttf");

    scoreText.setFont(font);
    scoreText.setCharacterSize(20);
    scoreText.setFillColor(sf::Color::White);
    scoreText.setPosition(10.f, 10.f);

    levelText.setFont(font);
    levelText.setCharacterSize(20);
    levelText.setFillColor(sf::Color::Yellow);
    levelText.setPosition(10.f, 40.f);
}

void HUD::update(const GameStats& stats) {
    scoreText.setString("Score: " + std::to_string(stats.getScore()));
    levelText.setString("Level: " + std::to_string(stats.getLevel()));
}

void HUD::draw(sf::RenderTarget& target) const {
    target.draw(scoreText);
    target.draw(levelText);
}
