#include "LevelManager.h"
#include <fstream>

LevelManager::LevelManager(const std::string& levelsDirectory)
    : levelsDir(levelsDirectory) {}

void LevelManager::reset() {
    currentLevel = 1;
}

std::string LevelManager::getCurrentLevelFile() const {
    return levelsDir + "/level" + std::to_string(currentLevel) + ".json";
}

bool LevelManager::loadNextLevel() {
    currentLevel++;
    std::string nextFile = getCurrentLevelFile();

    std::ifstream file(nextFile);
    return file.good();
}

