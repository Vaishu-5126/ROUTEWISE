#include <SFML/Graphics.hpp>
#include <cmath>
#include <vector>
#include <string>

#include "Graph.h"

struct City
{
    std::string name;
    sf::Vector2f position;
};

int main()
{
    sf::RenderWindow window(
        sf::VideoMode({1000,700}),
        "RouteWise"
    );

    window.setFramerateLimit(60);

    std::vector<City> cities =
    {
        {"College",{120.f,120.f}},
        {"Bus Stand",{300.f,150.f}},
        {"Railway",{250.f,350.f}},
        {"Mall",{520.f,250.f}},
        {"Airport",{730.f,320.f}},
        {"Hospital",{870.f,520.f}}
    };

    std::vector<std::pair<int,int>> roads =
    {
        {0,1},
        {0,2},
        {1,3},
        {2,3},
        {3,4},
        {4,5}
    };

    Graph graph(6);

    graph.addEdge(0,1,5);
    graph.addEdge(0,2,4);
    graph.addEdge(1,3,6);
    graph.addEdge(2,3,3);
    graph.addEdge(3,4,5);
    graph.addEdge(4,5,4);

    sf::Font font;

    if(!font.openFromFile("assets/fonts/Roboto-Regular.ttf"))
        return -1;

    int source = -1;
    int destination = -1;

    std::vector<int> shortestPath;
    int shortestDistance = 0;

    while(window.isOpen())
    {
        while(const auto event = window.pollEvent())
        {
            if(event->is<sf::Event::Closed>())
                window.close();

            if(const auto* mouse =
                event->getIf<sf::Event::MouseButtonPressed>())
            {
                if(mouse->button == sf::Mouse::Button::Left)
                {
                    sf::Vector2f pos(
                        static_cast<float>(mouse->position.x),
                        static_cast<float>(mouse->position.y));

                    for(int i=0;i<cities.size();i++)
                    {
                        float dx = pos.x - cities[i].position.x;
                        float dy = pos.y - cities[i].position.y;

                        if(std::sqrt(dx*dx + dy*dy) <= 18.f)
                        {
                            if(source == -1)
                            {
                                source = i;
                            }
                            else if(destination == -1 && i != source)
                            {
                                destination = i;

                                shortestPath =
                                    graph.dijkstra(source,destination);

                                shortestDistance =
                                    graph.getDistance(source,destination);
                            }
                            else
                            {
                                source = i;
                                destination = -1;
                                shortestDistance = 0;
                                shortestPath.clear();
                            }
                        }
                    }
                }
            }
        }

        window.clear(sf::Color(245,245,245));
                // ===============================
        // Draw Roads
        // ===============================

        for(auto road : roads)
        {
            sf::Color color = sf::Color::Black;

            for(size_t i = 0; i + 1 < shortestPath.size(); i++)
            {
                if((road.first == shortestPath[i] &&
                    road.second == shortestPath[i + 1]) ||

                   (road.second == shortestPath[i] &&
                    road.first == shortestPath[i + 1]))
                {
                    color = sf::Color::Red;
                    break;
                }
            }

            sf::Vertex line[] =
            {
                sf::Vertex(cities[road.first].position, color),
                sf::Vertex(cities[road.second].position, color)
            };

            window.draw(line, 2, sf::PrimitiveType::Lines);
        }

        // ===============================
        // Draw Cities
        // ===============================

        for(int i = 0; i < cities.size(); i++)
        {
            sf::CircleShape circle(15.f);

            if(i == source)
                circle.setFillColor(sf::Color::Green);
            else if(i == destination)
                circle.setFillColor(sf::Color::Red);
            else
                circle.setFillColor(sf::Color::Blue);

            circle.setOrigin({15.f,15.f});
            circle.setPosition(cities[i].position);

            window.draw(circle);

            sf::Text cityName(font);

            cityName.setString(cities[i].name);
            cityName.setCharacterSize(18);
            cityName.setFillColor(sf::Color::Black);

            cityName.setPosition({
                cities[i].position.x - 35.f,
                cities[i].position.y + 22.f
            });

            window.draw(cityName);
        }

        // ===============================
        // Title
        // ===============================

        sf::Text title(font);

        title.setString("RouteWise");
        title.setCharacterSize(28);
        title.setFillColor(sf::Color::Black);
        title.setPosition({20.f,20.f});

        window.draw(title);

        // ===============================
        // Information Panel
        // ===============================

        sf::Text info(font);

        info.setCharacterSize(20);
        info.setFillColor(sf::Color::Black);

        std::string s = "Source : ";

        if(source != -1)
            s += cities[source].name;
        else
            s += "None";

        s += "\nDestination : ";

        if(destination != -1)
            s += cities[destination].name;
        else
            s += "None";

        if(destination != -1)
        {
            s += "\n\nDistance : ";
            s += std::to_string(shortestDistance);
            s += " km";
        }

        info.setString(s);
        info.setPosition({20.f,60.f});

        window.draw(info);
                // ===============================
        // Display Window
        // ===============================

        window.display();
    }

    return 0;
}