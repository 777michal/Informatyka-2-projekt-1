#include "game.h"
#include "menu.h"
#include <SFML/Graphics.hpp>

int main()
{
   
    sf::RenderWindow menuWindow(sf::VideoMode(640, 480), "Menu Glowne");
    Menu menu(menuWindow.getSize().x, menuWindow.getSize().y);

    bool startGame = false;
    bool loadGame = false;

    
    while (menuWindow.isOpen())
    {
        sf::Event event;
        while (menuWindow.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
                menuWindow.close();

            if (event.type == sf::Event::KeyReleased) {
                if (event.key.code == sf::Keyboard::Up) {
                    menu.moveUp();
                }
                if (event.key.code == sf::Keyboard::Down) {
                    menu.moveDown();
                }
                if (event.key.code == sf::Keyboard::Return) {
                    
                    int x = menu.getPressedItem();
                    if (x == 0) { 
                        startGame = true;
                    }
                    if (x == 1) { 
                        startGame = true;
                        loadGame = true;
                    }
                    if (x == 2) { 
                        menuWindow.close();
                        return 0;
                    }
                    menuWindow.close(); 
                }
            }
        }
        
        menuWindow.clear(sf::Color::Black);
        menu.draw(menuWindow);
        menuWindow.display();
    }

    
    if (startGame) {
        Game game;
        game.run(loadGame); 
    }

    return 0;
}