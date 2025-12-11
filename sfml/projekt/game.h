#pragma once

#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include "paletka.h"
#include "ball.h"
#include "cegla.h"
#include "gamestate.h"

class Game
{
public:
    Game();
    void run(bool wczytajNaStarcie); 

private:
    void processEvents();
    void update(sf::Time dt);
    void render();

    sf::RenderWindow m_window;
    sf::Clock m_deltaClock;

    Paletka m_paletka;
    Ball m_pilka;
    std::vector<Cegla> m_bloki;

    float m_width;
    float m_height;
    
    sf::Vector2f m_rozmiarBloku; 
    bool m_gameOver;   

   
    sf::Font m_font;
    sf::Text m_scoreText;
    int m_score;

    sf::ConvexShape m_trojkat; 
};