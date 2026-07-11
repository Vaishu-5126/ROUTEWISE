#ifndef CITY_H
#define CITY_H

#include <SFML/Graphics.hpp>
#include <string>

class City
{
public:
    std::string name;
    sf::Vector2f position;

    City(const std::string& n, sf::Vector2f pos)
    {
        name = n;
        position = pos;
    }
};

#endif