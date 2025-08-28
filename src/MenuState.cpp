#include "MenuState.h"
#include "PlayState.h"
#include "Game.h"
#include <SFML/Graphics.hpp>

void MenuState::handleInput(Game& game) {
    sf::Event event;
    while (game.getWindow().pollEvent(event)) {
        if (event.type == sf::Event::Closed) {
            game.getWindow().close();
        }
        if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Enter) {
            game.changeState(std::make_unique<PlayState>(game));
            return;
        }
    }
}

void MenuState::update(Game& game, sf::Time deltaTime) {}

void MenuState::render(Game& game) {
    game.getBackground().draw(game.getWindow());
    auto& font = ResourceManager::getInstance().getFont("assets/Fonts/Raleway-Black.ttf");

    sf::Text text("ARKANOID\nPress ENTER to Play", font, 40);
    text.setFillColor(sf::Color::Green);
    text.setPosition(200, 250);

    game.getWindow().draw(text);
}

