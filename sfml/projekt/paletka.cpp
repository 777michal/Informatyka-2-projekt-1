#include "paletka.h"

Paletka::Paletka(float x_in, float y_in, float szerokosc_in, float wysokosc_in, float vx_in)
    : x(x_in),
      y(y_in),
      szerokosc(szerokosc_in),
      wysokosc(wysokosc_in),
      vx(vx_in)
{
    shape.setSize(sf::Vector2f(szerokosc, wysokosc));
    shape.setFillColor(sf::Color::White);
    shape.setPosition(x, y);
}

void Paletka::przesunLewo(float dt)
{
    x = x - vx * dt;
    shape.setPosition(x, y);
}

void Paletka::przesunPrawo(float dt)
{
    x = x + vx * dt;
    shape.setPosition(x, y);
}

void Paletka::ograniczRuch(float width)
{
    if (x < 0.0f) {
        x = 0.0f;
    }
    if (x + szerokosc > width) {
        x = width - szerokosc;
    }
    shape.setPosition(x, y);
}

void Paletka::draw(sf::RenderTarget &window)
{
    window.draw(shape);
}

void Paletka::setPosition(float newX, float newY)
{
    x = newX;
    y = newY;
    shape.setPosition(x, y);
}