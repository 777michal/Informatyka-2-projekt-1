#pragma once
#include <SFML/Graphics.hpp>

class Ball {
private:
    sf::CircleShape m_shape;
    sf::Vector2f m_velocity;

public:
    Ball(float radius, sf::Vector2f startPos, sf::Vector2f startVel);

    void update(float dt, float windowWidth, float windowHeight);
    void draw(sf::RenderTarget &window);

    void odbicieOdPaletki(const sf::RectangleShape &paddleShape);
    void odbijY(); 

    const sf::CircleShape &getShape() const { return m_shape; }

    
    sf::Vector2f getVelocity() const { return m_velocity; }
    void setVelocity(sf::Vector2f v) { m_velocity = v; }
    void setPosition(sf::Vector2f pos) { m_shape.setPosition(pos); }
};