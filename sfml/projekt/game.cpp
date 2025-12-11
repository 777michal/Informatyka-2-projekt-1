#include "game.h"
#include <algorithm>
#include <iostream>

Game::Game()
    : m_window(sf::VideoMode(640, 480), "Arkanoid - Gra"),
      m_paletka((640.0f - 80.0f) / 2.0f, 480.0f - 40.0f, 80.0f, 15.0f, 300.0f),
      m_pilka(10.0f, sf::Vector2f(640.0f / 2.0f, 480.0f / 2.0f), sf::Vector2f(150.0f, 150.0f))
{
    m_window.setFramerateLimit(60);
    m_width = 640.0f;
    m_height = 480.0f;
    m_gameOver = false;

    
    const int ILOSC_KOLUMN = 12;
    const int ILOSC_WIERSZY = 4;
    float sizeX = (m_width - (ILOSC_KOLUMN - 1) * 2.0f) / ILOSC_KOLUMN;
    float sizeY = 20.0f;
    m_rozmiarBloku = sf::Vector2f(sizeX, sizeY);

    for (int y = 0; y < ILOSC_WIERSZY; y++) {
        for (int x = 0; x < ILOSC_KOLUMN; x++) {
            float posX = x * (sizeX + 2.0f);
            float posY = y * (sizeY + 2.0f) + 60.0f;
            int zycie = (y >= 1) ? 2 : 1;

            m_bloki.emplace_back(sf::Vector2f{ posX, posY }, m_rozmiarBloku, zycie);
        }
    }

    
    if (!m_font.loadFromFile("arial.ttf")) {
        std::cerr << "Blad wczytania czcionki!" << std::endl;
    }
    m_score = 0;
    m_scoreText.setFont(m_font);
    m_scoreText.setCharacterSize(20);
    m_scoreText.setFillColor(sf::Color::White);
    m_scoreText.setPosition(10.f, 10.f);
    m_scoreText.setString("Punkty: 0");

    
    m_trojkat.setPointCount(3);
    m_trojkat.setPoint(0, sf::Vector2f(0.f, 0.f));
    m_trojkat.setPoint(1, sf::Vector2f(50.f, 0.f));
    m_trojkat.setPoint(2, sf::Vector2f(25.f, 70.f));
    
    
    m_trojkat.setFillColor(sf::Color(0, 255, 0, 150)); 
    m_trojkat.setPosition(m_width / 2.0f, m_height / 2.0f);
    m_trojkat.setOrigin(25.f, 35.f);
}

void Game::run(bool wczytajNaStarcie)
{
    
    if (wczytajNaStarcie) {
        GameState gs;
        if (gs.loadFromFile("zapis.txt")) {
            gs.apply(m_paletka, m_pilka, m_bloki, m_rozmiarBloku);
            std::cout << "Stan gry wczytany na starcie!" << std::endl;
        } else {
            std::cout << "Blad wczytywania pliku zapisu!" << std::endl;
        }
    }

    while (m_window.isOpen())
    {
        sf::Time dt = m_deltaClock.restart();

        processEvents();
        update(dt);

        if (m_gameOver) {
            m_window.close();
            break;
        }
        render();
    }
}

void Game::processEvents()
{
    sf::Event event;
    while (m_window.pollEvent(event))
    {
        if (event.type == sf::Event::Closed) {
            m_window.close();
        }
        
        if (event.type == sf::Event::KeyPressed) {
            if (event.key.code == sf::Keyboard::F5) {
                GameState gs;
                gs.capture(m_paletka, m_pilka, m_bloki);
                if (gs.saveToFile("zapis.txt")) std::cout << "Zapisano gre!" << std::endl;
            }
            if (event.key.code == sf::Keyboard::F6) {
                GameState gs;
                if (gs.loadFromFile("zapis.txt")) {
                    gs.apply(m_paletka, m_pilka, m_bloki, m_rozmiarBloku);
                    std::cout << "Wczytano gre!" << std::endl;
                }
            }
        }
    }
}

void Game::update(sf::Time dt)
{
    float dtSeconds = dt.asSeconds();

    
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left) || sf::Keyboard::isKeyPressed(sf::Keyboard::A))
        m_paletka.przesunLewo(dtSeconds);
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right) || sf::Keyboard::isKeyPressed(sf::Keyboard::D))
        m_paletka.przesunPrawo(dtSeconds);
    m_paletka.ograniczRuch(m_width);

    
    m_pilka.update(dtSeconds, m_width, m_height);
    m_pilka.odbicieOdPaletki(m_paletka.getShape());

    
    float ballBottom = m_pilka.getShape().getPosition().y + m_pilka.getShape().getRadius() * 2.0f;
    if (ballBottom >= m_height - 0.1f) { 
        m_gameOver = true;
        return; 
    }

    
    for (auto &blk : m_bloki) {
        if (!blk.czyZniszczony() &&
            m_pilka.getShape().getGlobalBounds().intersects(blk.getGlobalBounds()))
        {
            blk.trafienie();
            m_pilka.odbijY();

            
            m_score += 10;
            m_scoreText.setString("Punkty: " + std::to_string(m_score));
        }
    }

    
    m_bloki.erase(
        std::remove_if(m_bloki.begin(), m_bloki.end(), [](const Cegla &c) { return c.czyZniszczony(); }),
        m_bloki.end()
    );

    
    m_trojkat.rotate(90.f * dtSeconds);
    m_trojkat.move(60.f * dtSeconds, 40.f * dtSeconds);

    sf::Vector2f tPos = m_trojkat.getPosition();
    
    
    if (tPos.x > m_width + 50) tPos.x = -50;
    
    
    if (tPos.y > m_height + 50) tPos.y = -50;

    m_trojkat.setPosition(tPos);
}

void Game::render()
{
    m_window.clear(sf::Color::Black);

    m_paletka.draw(m_window);
    m_pilka.draw(m_window);

    for (auto &blk : m_bloki) {
        blk.draw(m_window);
    }

    
    m_window.draw(m_trojkat);

    
    m_window.draw(m_scoreText); 

    m_window.display();
}