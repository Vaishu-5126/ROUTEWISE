# RouteWise

An interactive shortest-route visualiser written in C++ with SFML.

## Features
- Click a source and a destination on the map
- Finds the shortest path using Dijkstra's algorithm
- Highlights the route in red and shows the distance

## Tech
C++17, SFML 3, weighted graph (adjacency list), priority queue

## Build and run
    g++ -std=c++17 main.cpp Graph.cpp -o RouteWise -lsfml-graphics -lsfml-window -lsfml-system
    ./RouteWise

Run it from the project folder so the font in `assets/fonts` can be found.
