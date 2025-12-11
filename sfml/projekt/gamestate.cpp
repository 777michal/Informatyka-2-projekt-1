#include "gamestate.h"
#include <fstream>
#include <iostream>

void GameState::capture(const Paletka& paletka, const Ball& pilka, const std::vector<Cegla>& cegly)
{
    paddlePosition = sf::Vector2f(paletka.getX(), paletka.getY());
    ballPosition = pilka.getShape().getPosition();
    ballVelocity = pilka.getVelocity();

    blocks.clear();
    for (const auto& c : cegly) {
        if (!c.czyZniszczony()) {
            BlockData bd;
            bd.x = c.getPosition().x;
            bd.y = c.getPosition().y;
            bd.hp = c.getHP();
            blocks.push_back(bd);
        }
    }
}

bool GameState::saveToFile(const std::string& filename)
{
    std::ofstream file(filename);
    if (!file.is_open()) return false;

    file << "PADDLE " << paddlePosition.x << " " << paddlePosition.y << "\n";
    file << "BALL " << ballPosition.x << " " << ballPosition.y << " " 
         << ballVelocity.x << " " << ballVelocity.y << "\n";
    
    file << "BLOCKS_COUNT " << blocks.size() << "\n";

    for (const auto& b : blocks) {
        file << b.x << " " << b.y << " " << b.hp << "\n";
    }

    file.close();
    return true;
}

bool GameState::loadFromFile(const std::string& filename)
{
    std::ifstream file(filename);
    if (!file.is_open()) return false;

    std::string header;
    
    file >> header; 
    if (header != "PADDLE") return false;
    file >> paddlePosition.x >> paddlePosition.y;

    file >> header; 
    if (header != "BALL") return false;
    file >> ballPosition.x >> ballPosition.y >> ballVelocity.x >> ballVelocity.y;

    file >> header; 
    if (header != "BLOCKS_COUNT") return false;
    
    size_t count;
    file >> count;
    
    blocks.clear();
    for (size_t i = 0; i < count; ++i) {
        BlockData bd;
        file >> bd.x >> bd.y >> bd.hp;
        blocks.push_back(bd);
    }

    return true;
}

void GameState::apply(Paletka& paletka, Ball& pilka, std::vector<Cegla>& cegly, sf::Vector2f brickSize)
{
    paletka.setPosition(paddlePosition.x, paddlePosition.y);
    pilka.setPosition(ballPosition);
    pilka.setVelocity(ballVelocity);

    cegly.clear();
    for (const auto& bd : blocks) {
        Cegla nowaCegla(sf::Vector2f(bd.x, bd.y), brickSize, bd.hp);
        cegly.push_back(nowaCegla);
    }
}