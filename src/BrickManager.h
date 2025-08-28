#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <memory>
#include <string>
#include "Brick.h"
#include "BrickFactory.h"

class BrickManager {
public:
    BrickManager() = default;

    void loadLevel(const std::string& filename, float windowWidth);
    void draw(sf::RenderTarget& target) const;

    std::vector<std::unique_ptr<Brick>>& getBricks() { return bricks; }
    const std::vector<std::unique_ptr<Brick>>& getBricks() const { return bricks; }

    bool allBreakablesDestroyed() const;

private:
    std::vector<std::unique_ptr<Brick>> bricks;
};
