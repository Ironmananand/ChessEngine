// use this command to compile the program
//   g++ main.cpp Board.cpp -o chess.exe -std=c++17 -lsfml-graphics -lsfml-window -lsfml-system


#include <SFML/Graphics.hpp>
#include <iostream>
#include <exception>
#include "Board.h"  // header file including the board class 


int main()
{
    try
    {
        sf::RenderWindow window(
            sf::VideoMode({640, 640}),
            "Chess",
            sf::Style::Titlebar | sf::Style::Close
        );
        
        // setting frame rate as 60 fps to avoid extra CPU , GPU usage 
        window.setFramerateLimit(60);

        // calls the board constructor to initialize the chess board and pieces
        Board board;

        while (window.isOpen())
        {   
            // mouse click or keyboard click is a event 
            // these events are stored in a queue and pollEvent gets the events one by one 
            while (const auto event = window.pollEvent())
            {
                // if user clicks the close button on the window
                if (event->is<sf::Event::Closed>())
                {
                    window.close();
                }

                // here mouse is a pointer which points to position of mouse click and button pressed
                if (const auto* mouse =
                    event->getIf<sf::Event::MouseButtonPressed>())
                {
                    // we ignore the right and other clicks only left click 
                    if (mouse->button == sf::Mouse::Button::Left)
                    {
                        // the pixels clicked are passed to handlleClick function 
                        // SFML gives the mouse position in pixels and we convert it to row and column in the board class 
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
                // getgameStatus returns the current status of the game like "White's turn", "Black's turn" , "Checkmate", "Stalemate"
                sf::String("Khelega Chess  | ") + board.getGameStatus()
            );
            window.clear();

            board.draw(window);

            window.display();
        }
    }
    // using basic exception handling to print the error (if any )
    catch (const std::exception& e)
    {
        std::cerr << e.what() << std::endl;
        return 1; // for the error case 
    }

    return 0; // for the success 
}
