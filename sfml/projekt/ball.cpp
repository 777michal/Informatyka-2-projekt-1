#include "ball.h"
#include <cmath>

Ball::Ball(float radius, sf::Vector2f startPos, sf::Vector2f startVel)
    : m_shape(radius),
      m_velocity(startVel)
{
    m_shape.setFillColor(sf::Color::White);
    m_shape.setPosition(startPos);
}

void Ball::update(float dt, float windowWidth, float windowHeight)
{
    
    sf::Vector2f pos = m_shape.getPosition();
    pos.x += m_velocity.x * dt;
    pos.y += m_velocity.y * dt;

    float r = m_shape.getRadius();
    float diameter = 2.0f * r;

    
    if (pos.x < 0.0f) {
        pos.x = 0.0f;
        m_velocity.x = -m_velocity.x;
    }
    if (pos.x + diameter > windowWidth) {
        pos.x = windowWidth - diameter;
        m_velocity.x = -m_velocity.x;
    }

    
    if (pos.y < 0.0f) {
        pos.y = 0.0f;
        m_velocity.y = -m_velocity.y;
    }

    
    if (pos.y + diameter > windowHeight) {
        pos.y = windowHeight - diameter;
        
    }

    m_shape.setPosition(pos);
}

void Ball::odbicieOdPaletki(const sf::RectangleShape &paddleShape)
{
    if (m_shape.getGlobalBounds().intersects(paddleShape.getGlobalBounds())) {
        
        m_velocity.y = -std::fabs(m_velocity.y);

        
        sf::FloatRect paddleBounds = paddleShape.getGlobalBounds();
        sf::Vector2f pos = m_shape.getPosition();
        float r = m_shape.getRadius();
        pos.y = paddleBounds.top - 2.0f * r - 1.0f;
        m_shape.setPosition(pos);
    }
}

void Ball::odbijY()
{
    m_velocity.y = -m_velocity.y;
}

void Ball::draw(sf::RenderTarget &window)
{
    window.draw(m_shape);
}
