#include "menu.h"
#include <iostream>

Menu::Menu(float width, float height) {
    if (!font.loadFromFile("arial.ttf")) {
        std::cerr << "Nie udalo sie wczytac czcionki arial.ttf!" << std::endl;
        
    }

    std::string options[] = { "Graj", "Wczytaj gre", "Wyjscie" };
    
    for (int i = 0; i < 3; i++) {
        sf::Text text;
        text.setFont(font);
        text.setString(options[i]);
        text.setFillColor(sf::Color::White);
        text.setPosition(sf::Vector2f(width / 2 - 50, height / 4 * (i + 1)));
        menuItems.push_back(text);
    }

    selectedItemIndex = 0;
}

void Menu::draw(sf::RenderWindow &window) {
    for (int i = 0; i < menuItems.size(); i++) {
        if (i == selectedItemIndex)
            menuItems[i].setFillColor(sf::Color::Red);
        else
            menuItems[i].setFillColor(sf::Color::White);
        
        window.draw(menuItems[i]);
    }
}

void Menu::moveUp() {
    if (selectedItemIndex - 1 >= 0) {
        selectedItemIndex--;
    }
}

void Menu::moveDown() {
    if (selectedItemIndex + 1 < menuItems.size()) {
        selectedItemIndex++;
    }
}