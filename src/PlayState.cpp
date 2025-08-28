#include "PlayState.h"
#include "PauseState.h"
#include "GameOverState.h"
#include "YouWinState.h"
#include "Game.h"
#include "BiggerPlatformEffect.h"
#include "SmallerPlatformEffect.h"
#include "FasterBallEffect.h"
#include "SlowerBallEffect.h"
#include "ShooterPlatformEffect.h"
#include <cmath>

PlayState::PlayState(Game& game)
    : platform(300.f, 550.f, 100.f, 20.f)
    , ball(350.f, 530.f, 10.f)
    , levelManager("assets/levels")
    , rng(std::random_device{}())
    , bonusChance(0.0f, 1.0f)
{
    game.getStats().reset();
    platform.setWorldWidth(static_cast<float>(game.getWindow().getSize().x));
    loadLevelForCurrentWindow(game);
    hud.update(game.getStats());
}

void PlayState::handleInput(Game& game) {
    sf::Event event;
    while (game.getWindow().pollEvent(event)) {
        if (event.type == sf::Event::Closed)
            game.getWindow().close();

        if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::P) {
            game.pushState(std::make_unique<PauseState>());
            return;
        }
    }

    platformDirection = 0.f;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left))  platformDirection -= 1.f;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right)) platformDirection += 1.f;

    if (platform.isShootingEnabled()) {
        if (shootElapsed >= shootCooldown) {
            bullets.emplace_back(
                platform.getPosition().x + platform.getSize().x / 2.f,
                platform.getPosition().y,
                -300.f
            );
            shootElapsed = sf::Time::Zero;
        }
    }
}

void PlayState::update(Game& game, sf::Time deltaTime) {
    shootElapsed += deltaTime;

    updateMovement(deltaTime);
    handleBallPlatformCollision();
    handleBallBrickCollisions(game);

    if (handleWorldBounds(game)) return;

    updateBonuses(game, deltaTime);
    updateActiveEffects(deltaTime, game);
    updateBullets(game, deltaTime);

    if (handleLevelProgression(game)) return;

    hud.update(game.getStats());
}

void PlayState::render(Game& game) {
    game.getBackground().draw(game.getWindow());

    platform.draw(game.getWindow());
    ball.draw(game.getWindow());
    bricks.draw(game.getWindow());

    for (auto& bonus : bonuses)  bonus->draw(game.getWindow());
    for (auto& bullet : bullets) bullet.draw(game.getWindow());

    hud.draw(game.getWindow());
}

void PlayState::loadLevelForCurrentWindow(Game& game) {
    const float windowWidth = static_cast<float>(game.getWindow().getSize().x);
    bricks.loadLevel(levelManager.getCurrentLevelFile(), windowWidth);
}

void PlayState::resetForNewLevel(Game& game) {
    platform = Platform(300.f, 550.f, 100.f, 20.f);
    platform.setWorldWidth(static_cast<float>(game.getWindow().getSize().x));

    ball = Ball(350.f, 530.f, 10.f);

    bonuses.clear();
    activeEffects.clear();
    bullets.clear();
}

void PlayState::updateMovement(sf::Time dt) {
    platform.move(platformDirection, dt);
    ball.update(dt);
}

void PlayState::handleBallPlatformCollision() {
    if (ball.getBounds().intersects(platform.getBounds())) {
        ball.bounceY();
    }
}

void PlayState::handleBallBrickCollisions(Game& game) {
    for (auto& brick : bricks.getBricks()) {
        if (brick->isDestroyed()) continue;

        if (ball.getBounds().intersects(brick->getBounds())) {
            brick->onHit();

            if (brick->isDestroyed() && brick->isBreakable()) {
                game.getStats().addScore(1);
                maybeSpawnBonusAfterDestroy(game, brick->getBounds());
            }

            const auto ballBounds  = ball.getBounds();
            const auto brickBounds = brick->getBounds();

            const float overlapLeft   = (ballBounds.left + ballBounds.width) - brickBounds.left;
            const float overlapRight  = (brickBounds.left + brickBounds.width) - ballBounds.left;
            const float overlapTop    = (ballBounds.top + ballBounds.height) - brickBounds.top;
            const float overlapBottom = (brickBounds.top + brickBounds.height) - ballBounds.top;

            const bool ballFromLeft = std::abs(overlapLeft) < std::abs(overlapRight);
            const bool ballFromTop  = std::abs(overlapTop)  < std::abs(overlapBottom);

            const float minOverlapX = ballFromLeft ? overlapLeft : -overlapRight;
            const float minOverlapY = ballFromTop  ? overlapTop  : -overlapBottom;

            if (std::abs(minOverlapX) < std::abs(minOverlapY)) {
                ball.bounceX();
                ball.move(minOverlapX, 0.f);
            } else {
                ball.bounceY();
                ball.move(0.f, minOverlapY);
            }
            break;
        }
    }
}

void PlayState::maybeSpawnBonusAfterDestroy(Game& /*game*/, const sf::FloatRect& where) {
    if (bonusChance(rng) >= 0.3f) return;

    const float x = where.left + where.width  * 0.5f;
    const float y = where.top  + where.height * 0.5f;

    const float roll = bonusChance(rng);
    if      (roll < 0.2f) bonuses.push_back(std::make_unique<Bonus>(x, y, std::make_unique<BiggerPlatformEffect>(),  sf::Color::Green));
    else if (roll < 0.4f) bonuses.push_back(std::make_unique<Bonus>(x, y, std::make_unique<SmallerPlatformEffect>(), sf::Color::Yellow));
    else if (roll < 0.6f) bonuses.push_back(std::make_unique<Bonus>(x, y, std::make_unique<FasterBallEffect>(),     sf::Color::Magenta));
    else if (roll < 0.8f) bonuses.push_back(std::make_unique<Bonus>(x, y, std::make_unique<SlowerBallEffect>(),     sf::Color::Red));
    else                  bonuses.push_back(std::make_unique<Bonus>(x, y, std::make_unique<ShooterPlatformEffect>(), sf::Color::Cyan));
}

void PlayState::updateBonuses(Game& game, sf::Time dt) {
    for (auto it = bonuses.begin(); it != bonuses.end(); ) {
        (*it)->update(dt);

        if ((*it)->getBounds().intersects(platform.getBounds())) {
            auto eff = (*it)->takeEffect();
            auto cat = eff->getCategory();

            if (activeEffects[cat]) {
                activeEffects[cat]->remove(platform, ball);
            }

            eff->apply(platform, ball);
            activeEffects[cat] = std::move(eff);

            it = bonuses.erase(it);
        }
        else if ((*it)->getBounds().top > game.getWindow().getSize().y) {
            it = bonuses.erase(it);
        }
        else {
            ++it;
        }
    }
}

void PlayState::updateActiveEffects(sf::Time dt, Game& /*game*/) {
    for (auto it = activeEffects.begin(); it != activeEffects.end(); ) {
        if (it->second->update(dt, platform, ball)) {
            it = activeEffects.erase(it);
        } else {
            ++it;
        }
    }
}

void PlayState::updateBullets(Game& game, sf::Time dt) {
    for (auto it = bullets.begin(); it != bullets.end(); ) {
        it->update(dt);

        bool hitSomething = false;
        for (auto& brick : bricks.getBricks()) {
            if (!brick->isDestroyed() && it->getBounds().intersects(brick->getBounds())) {
                brick->onHit();
                if (brick->isBreakable() && brick->isDestroyed()) {
                    game.getStats().addScore(1);
                }
                hitSomething = true;
                break;
            }
        }

        if (hitSomething || it->getBounds().top < 0) {
            it = bullets.erase(it);
        } else {
            ++it;
        }
    }
}

bool PlayState::handleWorldBounds(Game& game) {
    if (ball.getBounds().left <= 0 ||
        ball.getBounds().left + ball.getBounds().width >= game.getWindow().getSize().x)
    {
        ball.bounceX();
    }
    if (ball.getBounds().top <= 0) {
        ball.bounceY();
    }
    if (ball.getBounds().top > game.getWindow().getSize().y) {
        game.changeState(std::make_unique<GameOverState>());
        return true;
    }
    return false;
}

bool PlayState::handleLevelProgression(Game& game) {
    if (!bricks.allBreakablesDestroyed()) return false;

    if (levelManager.loadNextLevel()) {
        loadLevelForCurrentWindow(game);
        resetForNewLevel(game);
        game.getStats().setLevel(levelManager.getCurrentLevel());
    } else {
        game.changeState(std::make_unique<YouWinState>());
        return true;
    }
    return false;
}