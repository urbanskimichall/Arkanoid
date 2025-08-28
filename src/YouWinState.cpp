#include "YouWinState.h"
#include "MenuState.h"
#include "Game.h"
#include <SFML/Graphics.hpp>
#include <sstream>

void YouWinState::handleInput(Game& game) {
    sf::Event event;
    while (game.getWindow().pollEvent(event)) {
        if (event.type == sf::Event::Closed) {
            game.getWindow().close();
        }
        if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Escape) {
            game.changeState(std::make_unique<MenuState>());
            return;
        }
    }
}

void YouWinState::update(Game& game, sf::Time deltaTime) {
    //
}

void YouWinState::render(Game& game) {
    game.getBackground().draw(game.getWindow());
    auto& font = ResourceManager::getInstance().getFont("assets/Fonts/Raleway-Black.ttf");

    std::stringstream ss;
    ss << "YOU WIN!\n"
       << "Final Score: " << game.getStats().getScore() << "\n"
       << "Levels completed: " << game.getStats().getLevel() << "\n\n"
       << "Press ESC to return to menu";

    sf::Text text(ss.str(), font, 36);
    text.setFillColor(sf::Color::Green);
    text.setPosition(120, 200);

    game.getWindow().draw(text);
}
