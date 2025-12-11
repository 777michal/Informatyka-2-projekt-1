#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include "paletka.h"
#include "ball.h"
#include "cegla.h"

struct BlockData {
    float x, y;
    int hp;
};

class GameState {
private:
    sf::Vector2f paddlePosition;
    sf::Vector2f ballPosition;
    sf::Vector2f ballVelocity;
    std::vector<BlockData> blocks;

public:
    void capture(const Paletka& paletka, const Ball& pilka, const std::vector<Cegla>& cegly);
    bool saveToFile(const std::string& filename);
    bool loadFromFile(const std::string& filename);
    void apply(Paletka& paletka, Ball& pilka, std::vector<Cegla>& cegly, sf::Vector2f brickSize);
};