#pragma once
#include <SFML/Graphics.hpp>

class Paletka {
public:
    Paletka(float x_in, float y_in, float szerokosc_in, float wysokosc_in, float vx_in);

    void przesunLewo(float dt);
    void przesunPrawo(float dt);
    void ograniczRuch(float width);

    void draw(sf::RenderTarget &window);

    float getX() const { return x; }
    float getY() const { return y; }
    float getSzerokosc() const { return szerokosc; }
    float getWysokosc() const { return wysokosc; }
    const sf::RectangleShape &getShape() const { return shape; }


    void setPosition(float newX, float newY);

private:
    float x;
    float y;
    float szerokosc;
    float wysokosc;
    float vx; 

    sf::RectangleShape shape;
};