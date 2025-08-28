#ifndef LEVELMANAGER_H
#define LEVELMANAGER_H

#include <string>
#include <vector>

class LevelManager {
public:
    LevelManager(const std::string& levelsDirectory);

    void reset();
    std::string getCurrentLevelFile() const;
    bool loadNextLevel();
    int getCurrentLevel() const { return currentLevel; }

private:
    std::string levelsDir;
    int currentLevel = 1;
};

#endif // LEVELMANAGER_H

