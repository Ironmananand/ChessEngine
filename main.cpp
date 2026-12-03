
#include <SFML/Graphics.hpp>
#include <iostream>
#include "Board.h"

int main()
{
    try
    {
        sf::RenderWindow window(
            sf::VideoMode({640, 640}),
            "Chess Engine",
            sf::Style::Titlebar | sf::Style::Close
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

                // Handle mouse clicks
                if (const auto* mouse =
                    event->getIf<sf::Event::MouseButtonPressed>())
                {
                    if (mouse->button == sf::Mouse::Button::Left)
                    {
                        board.handleClick(
                            mouse->position.x,
                            mouse->position.y
                        );
                    }
                }
            }

            if (!window.isOpen())
                break;
            
            window.setTitle(
                sf::String("Chess Engine | ") + board.getGameStatus()
            );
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
