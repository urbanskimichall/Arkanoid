#include "PauseState.h"
#include "Game.h"
#include <SFML/Graphics.hpp>

PauseState::PauseState() {
    overlay.setFillColor(sf::Color(0, 0, 0, 150));

    auto& font = ResourceManager::getInstance().getFont("assets/Fonts/Raleway-Black.ttf");
    text.setFont(font);
    text.setString("PAUSED\nPress P to resume");
    text.setCharacterSize(36);
    text.setFillColor(sf::Color::White);
    text.setPosition(200.f, 250.f);
}

void PauseState::handleInput(Game& game) {
    sf::Event event;
    while (game.getWindow().pollEvent(event)) {
        if (event.type == sf::Event::Closed)
            game.getWindow().close();
        if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::P)
            game.popState();
    }
}

void PauseState::update(Game& game, sf::Time deltaTime) {
    //
}

void PauseState::render(Game& game) {
    sf::RenderWindow& window = game.getWindow();

    auto size = window.getSize();
    overlay.setSize(sf::Vector2f(static_cast<float>(size.x), static_cast<float>(size.y)));

    if (auto* prev = game.getPreviousState()) {
        prev->render(game);
    }

    window.draw(overlay);
    window.draw(text);
}


