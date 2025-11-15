#include <SFML/Graphics.hpp>
#include <iostream>
#include <algorithm>
#include <cmath>

int main(){
    //data 
    int data[]= {1, 3, 2, 5, 4, 7};
    int data_n = sizeof(data) / sizeof(data[0]);
    int data_max = *std::max_element(data, data + data_n);

    //create window
    sf::ContextSettings settings;
    settings.antiAliasingLevel = 4;
    sf::RenderWindow window(sf::VideoMode({800, 600}), ":)", sf::State::Windowed, settings);
    
    //dot
    sf::CircleShape dot;
    dot.setFillColor(sf::Color(0,170, 255));

    //line
    sf::RectangleShape line;
    line.setFillColor(sf::Color(0, 170, 255));


//events
    while (window.isOpen()){    
         while (std::optional event = window.pollEvent())
{
    // when close button is clicked
    if (event->is<sf::Event::Closed>())
    {
        window.close();
    }

    // when window is resized
    if (const auto* resized = event->getIf<sf::Event::Resized>())
    {
        sf::FloatRect visibleArea({0.f, 0.f}, sf::Vector2f(resized->size));
        window.setView(sf::View(visibleArea));
    }
}
          


        //size of window    
        float window_w = static_cast<float>(window.getSize().x);
        float window_h = static_cast<float>(window.getSize().y);
        float window_min = std::min(window_w, window_h);

        //parameters 
        float space = window_w / data_n;
        float scale = 0.9f * window_h / data_max;
        float radius = 0.02f * window_min;
        float width = radius / 2;
        float x_old;
        float y_old;
        

        //fill window with color
        window.clear(sf::Color(127, 127, 127));

        
        //draw
        dot.setRadius(radius);
        dot.setOrigin({radius, radius});
        line.setSize({100.f, width});
        line.setOrigin({0.f, width/2});
        for (int i = 0; i < data_n; i++){

            //dot 
            float x = (i + 0.5f) * space; 
            float y = window_h - (data[i] * scale);
            dot.setPosition({x,y});
            window.draw(dot);

            //line
            if (i > 0){
                float dx = x_old - x;
                float dy = y_old - y;
                float angle = std::atan2(dy, dx);
                float length = std::sqrt(dx * dx + dy * dy);
                line.setSize({length, width});
                line.setRotation(sf::radians(angle));
                line.setPosition({x, y});
                window.draw(line);
            }

            //store old values 
            x_old = x;
            y_old = y;
        }

        //display 
        window.display();
    }


    return 0; 
}