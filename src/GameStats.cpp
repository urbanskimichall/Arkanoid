#include "GameStats.h"

GameStats::GameStats() : score(0), level(1){}

void GameStats::reset() {
    score = 0;
    level = 1;
}

void GameStats::addScore(int points) {
    score += points;
}

int GameStats::getScore() const {
    return score;
}

void GameStats::setLevel(int lvl) {
    level = lvl;
}

int GameStats::getLevel() const {
    return level;
}

