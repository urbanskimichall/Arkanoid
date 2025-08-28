#include "Game.h"
#include "MenuState.h"

Game::Game()
: window(sf::VideoMode(800, 600), "Arkanoid"),
  background("assets/background.png", window)
{
    pushState(std::make_unique<MenuState>());
}

void Game::run() {
    sf::Clock clock;

    while (window.isOpen()) {
        sf::Time deltaTime = clock.restart();

        if (auto* s = peekState()) {
            s->handleInput(*this);
        } else continue;

        if (auto* s = peekState()) {
            s->update(*this, deltaTime);
        } else continue;

        window.clear();

        if (auto* s = peekState()) {
            s->render(*this);
        }

        window.display();
    }
}

void Game::pushState(std::unique_ptr<GameState> state) {
    states.push_back(std::move(state));
}

void Game::popState() {
    if (!states.empty()) {
        states.pop_back();
    }
}

void Game::changeState(std::unique_ptr<GameState> state) {
    if (!states.empty()) popState();
    pushState(std::move(state));
}

GameState* Game::peekState() {
    if (states.empty()) return nullptr;
    return states.back().get();
}

GameState* Game::getPreviousState() {
    if (states.size() < 2) return nullptr;
    return states[states.size() - 2].get();
}

