#include "BrickManager.h"
#include <nlohmann/json.hpp>
#include <fstream>
#include <stdexcept>

using json = nlohmann::json;

void BrickManager::loadLevel(const std::string& filename, float windowWidth) {
    bricks.clear();

    std::ifstream file(filename);
    if (!file.is_open()) {
        throw std::runtime_error("Nie mogę otworzyć pliku: " + filename);
    }

    json j;
    file >> j;

    int rows = j["rows"];
    int cols = j["cols"];
    float w = j["brickWidth"];
    float h = j["brickHeight"];
    float offsetY = j.value("offsetY", 50.f);

    float totalWidth = cols * (w + 5.f) - 5.f;
    float offsetX = (windowWidth - totalWidth) / 2.f;

    auto layout = j["layout"];

    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < cols; c++) {
            std::string type = layout[r][c];
            float x = offsetX + c * (w + 5.f);
            float y = offsetY + r * (h + 5.f);

            if (auto brick = BrickFactory::createBrick(type, x, y, w, h)) {
                bricks.push_back(std::move(brick));
            }
        }
    }
}

void BrickManager::draw(sf::RenderTarget& target) const {
    for (const auto& brick : bricks) {
        brick->draw(target);
    }
}

bool BrickManager::allBreakablesDestroyed() const {
    for (const auto& brick : bricks) {
        if (brick->isBreakable() && !brick->isDestroyed()) {
            return false;
        }
    }
    return true;
}
