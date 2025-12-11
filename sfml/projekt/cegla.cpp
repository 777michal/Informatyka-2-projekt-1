#include "cegla.h"


const std::array<sf::Color, 4> Cegla::colorLUT = {
    sf::Color::Transparent,
    sf::Color::Yellow,
    sf::Color::Magenta,
    sf::Color::Red,
};

Cegla::Cegla(sf::Vector2f startPo, sf::Vector2f rozmiar, int L)
{
    if (L < 0) L = 0;
    if (L > 3) L = 3;

    punktyZycia = L;
    jestZniszczony = (punktyZycia <= 0);

    this->setSize(rozmiar);
    this->setPosition(startPo);
    this->setOutlineThickness(1.f);
    this->setOutlineColor(sf::Color::White);
    aktualizujKolor();
}

void Cegla::trafienie()
{
    if (jestZniszczony)
        return;

    punktyZycia--;
    if (punktyZycia <= 0) {
        punktyZycia = 0;
        jestZniszczony = true;
    }

    aktualizujKolor();
}

void Cegla::aktualizujKolor()
{
    if (punktyZycia >= 0 && punktyZycia <= 3) {
        this->setFillColor(colorLUT[punktyZycia]);
    }
}

void Cegla::draw(sf::RenderTarget &window)
{
    if (!jestZniszczony) {
        window.draw(*this);
    }
}
