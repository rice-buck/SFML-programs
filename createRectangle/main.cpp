#include <SFML/Graphics.hpp>
#include <iostream>

int main(){

    //create window
    sf::RenderWindow window(sf::VideoMode({800, 600}), "Title");

    //create rectangle
    sf::RectangleShape rectangle({400.f, 200.f});

    //color and outline
    rectangle.setFillColor(sf::Color(255, 213, 128));
    rectangle.setOutlineThickness(20.f);
    rectangle.setOutlineColor(sf::Color(255, 170, 0));

    //set new origin to center of rectangle. origin is top left by defualt
    rectangle.setOrigin({200.f, 100.f});

    //transformation
    rectangle.setPosition({400.f, 300.f});
    rectangle.setRotation(sf::degrees(30.f));
    rectangle.setScale({1.5f, 1.f});

    //while window is still open
    while(window.isOpen())
    {
        //handle events
        while (std::optional event = window.pollEvent()){
            // when close button is clicked
            if (event->is<sf::Event::Closed>()){
                //close window
                window.close();
            }
            //when window is resized
            else if (event->is<sf::Event::Resized>()){
            //update view 
                sf::View view({400.f, 300.f}, sf::Vector2f(window.getSize()));
                window.setView(view);
            }
        }

        //fill window with color
        window.clear(sf::Color(127, 127, 127));

        //draw
        window.draw(rectangle);

        //display 
        window.display();
    }


    return 0; 
}