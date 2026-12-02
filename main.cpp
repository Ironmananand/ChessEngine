
#include <SFML/Graphics.hpp>
#include <iostream>
#include "Board.h"

int main()
{
    try
    {
        sf::RenderWindow window(
            sf::VideoMode({640, 640}),
            "Chess Engine"
        );

        window.setFramerateLimit(60);

        Board board;

        while (window.isOpen())
        {
            while (const auto event = window.pollEvent())
            {
                if (event->is<sf::Event::Closed>())
                {
                    window.close();
                }
            }

            window.clear();

            board.draw(window);

            window.display();
        }
    }
    catch (const std::exception& e)
    {
        std::cerr << e.what() << std::endl;
        return 1;
    }

    return 0;
}
