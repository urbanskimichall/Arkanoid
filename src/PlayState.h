#ifndef PLAYSTATE_H
#define PLAYSTATE_H

#include <list>
#include <map>
#include <random>
#include <memory>
#include "GameState.h"
#include "Platform.h"
#include "Ball.h"
#include "BrickManager.h"
#include "LevelManager.h"
#include "Bonus.h"
#include "BonusEffect.h"
#include "Bullet.h"
#include "HUD.h"

class Game;

class PlayState : public GameState {
public:
    explicit PlayState(Game& game);

    void handleInput(Game& game) override;
    void update(Game& game, sf::Time deltaTime) override;
    void render(Game& game) override;

private:
    Platform platform;
    Ball     ball;
    BrickManager bricks;
    LevelManager levelManager;

    float platformDirection = 0.f;
    std::list<Bullet> bullets;
    sf::Time shootCooldown = sf::seconds(0.3f);
    sf::Time shootElapsed  = sf::Time::Zero;

    std::list<std::unique_ptr<Bonus>> bonuses;
    std::map<BonusCategory, std::unique_ptr<BonusEffect>> activeEffects;

    std::mt19937 rng;
    std::uniform_real_distribution<float> bonusChance; // [0..1]

    HUD hud;

    void loadLevelForCurrentWindow(Game& game);
    void resetForNewLevel(Game& game);

    void updateMovement(sf::Time dt);
    void handleBallPlatformCollision();
    void handleBallBrickCollisions(Game& game);
    void maybeSpawnBonusAfterDestroy(Game& game, const sf::FloatRect& where);
    void updateBonuses(Game& game, sf::Time dt);
    void updateActiveEffects(sf::Time dt, Game& game);
    void updateBullets(Game& game, sf::Time dt);

    bool handleWorldBounds(Game& game);
    bool handleLevelProgression(Game& game);
};

#endif // PLAYSTATE_H
