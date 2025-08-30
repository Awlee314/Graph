/*
    Oliver Jones
    Created August 10th, 2024
    Last Modified September 1, 2024
    Description: A graphing calculator that converts a user's text input into a mathematical expression and plots it on the Cartesian Plane.

*/


#include <SFML/Graphics.hpp>
#include <iostream>
#include "tinyexpr.h"
#include <cmath>
#include <string>


using std::cout;
using std::endl;
using std::string;
using std::stoi;

void eval(double * outputs, unsigned int width, unsigned int height, double xscale, double yscale, double x_centre, const char * text)
{
    double x;
    int err;
    double i = 0;
    int count = 0;
    const te_variable x_lib[] = {"x", &x};
    te_expr * expression = te_compile(text, x_lib, 1, &err);
    for(x = (-xscale/2 + x_centre); x <= (x_centre + xscale/2); x=x+(xscale/(double)width)) // holds all x values with step size of xscale/width
    {
        outputs[count] = te_eval(expression);
        count++;
    }
    te_free(expression);
}




int main()
{

    // create window
    unsigned int width = 800;
    unsigned int height = 800;
    double widthf = (double)width;
    double heightf = (double)height;
    double xscale = 10; // sets x axis to be _ units long
    double yscale = 10; // sets y axis to be _ units long
    double x_centre = 0;
    double y_centre = 0;
    unsigned int box_h = 200;
    bool x_setting = false;
    bool y_setting = false;
    bool centre_setting = false;
    bool in_settings = false;
    bool add_text = true; // boolean value which determines if the inputted text is added onscreen
    sf::Font font;
    font.loadFromFile("Courier Prime Code.ttf");
    sf::String input;
    sf::String intro_prompt = "Enter an expression in terms of x below or type 'settings' :";
    sf::String prompt_toshow;
    sf::Text expression;
    expression.setFont(font);
    expression.setCharacterSize(15);
    sf::ContextSettings smooth;
    smooth.antialiasingLevel = 8;
    sf::RenderWindow graph;
    sf::VertexArray axis(sf::Lines, 44);
    sf::VertexArray function(sf::LineStrip, width); // use set of connected lines to approximate shape of function
    sf::VertexArray box(sf::LinesStrip, 5); // outlines the user interface box
    sf::VertexArray blackbox(sf::Quads, 4); // used to clear bottom section of screen
    sf::Text settings;
    settings.setFont(font);
    settings.setCharacterSize(15);

    graph.create(sf::VideoMode(width,height), "Graph", sf::Style::Close, smooth);
    double * outputs = new double[width];


    while(graph.isOpen())
    {

        settings.setFillColor(sf::Color::White);
        settings.setPosition(sf::Vector2f(2, (height-box_h)));
        expression.setFillColor(sf::Color::Cyan);
        expression.setPosition(sf::Vector2f(2, (height-box_h)+15));
        graph.clear(sf::Color::Black);

        // drawing the axis
        axis[0].position = sf::Vector2f(0, (unsigned int)(y_centre*((heightf-(double)box_h)/yscale)+(height-box_h)/2)); // x axis
        axis[0].color = sf::Color::White;
        axis[1].position = sf::Vector2f(width, (unsigned int)(y_centre*((heightf-(double)box_h)/yscale)+(height-box_h)/2)); // x axis
        axis[1].color = sf::Color::White;
        axis[2].position = sf::Vector2f(-1*(int)(x_centre*(widthf/xscale))+width/2, 0); // y axis
        axis[2].color = sf::Color::White;
        axis[3].position = sf::Vector2f(-1*(int)(x_centre*(widthf/xscale))+width/2 ,(height-box_h)); // y axis
        axis[3].color = sf::Color::White;
            // drawing tick marks
            // int ticks = 4;
            // for(double l = 0; l < 10; l++) // draw x axis tick marks always make 10
            // {
            //     axis[ticks].position = sf::Vector2f(floor(l*widthf/xscale), (height-box_h)/2+6);
            //     ticks++;
            //     axis[ticks].position = sf::Vector2f(floor(l*width/xscale), (height-box_h)/2-6);
            //     ticks++;

            // }
            // for(double s = 0; s < 10; s++)
            // {
            //     axis[ticks].position = sf::Vector2f(width/2-6, floor(s*(height-box_h)/yscale));
            //     ticks++;
            //     axis[ticks].position = sf::Vector2f(width/2+6, floor(s*(height-box_h)/yscale));
            //     ticks++;
            // }
        // drawing black box to clear
        blackbox[0].position = sf::Vector2f(0, (height-box_h));
        blackbox[1].position = sf::Vector2f(width, (height-box_h));
        blackbox[2].position = sf::Vector2f(width, height);
        blackbox[3].position = sf::Vector2f(0, height);
        blackbox[0].color = sf::Color::Black;
        blackbox[1].color = sf::Color::Black;
        blackbox[2].color = sf::Color::Black;
        blackbox[3].color = sf::Color::Black;

        box[0].position = sf::Vector2f(0, (height-box_h));
        box[1].position = sf::Vector2f(width, (height-box_h));
        box[2].position = sf::Vector2f(width, height);
        box[3].position = sf::Vector2f(0, height);
        box[4].position = sf::Vector2f(0, (height-box_h));
        box[0].color = sf::Color::Green;
        box[1].color = sf::Color::Green;
        box[2].color = sf::Color::Green;
        box[3].color = sf::Color::Green;
        box[4].color = sf::Color::Green;


        

        
        const char* text_input = input.toAnsiString().c_str();
        eval(outputs, width, height, xscale, yscale, x_centre, text_input); // evaluates the function and stores the result in the output array

        // graph the points
        for(int v = 0; v < width; v++)
        {
            // (heightf-box_h) is effective pixel height
            // (heightf-box_h)/yscale appropriately scales 1 unit/number of pixels
            function[v].position = sf::Vector2f(v, -1*((heightf-(double)box_h)/yscale)*(outputs[v])+(heightf-(double)box_h)/2 + y_centre*(heightf-(double)box_h)/yscale); // plot each pixel for x and scale to the middle for the y points
            function[v].color = sf::Color::Green;
        }
        graph.draw(axis); // draws axis
        graph.draw(function); // draws approximation to given function
        graph.draw(blackbox); // clears any functions going into the lower part of the screen
        graph.draw(box); // draws user input box
        graph.draw(expression); // writes user text on screen
        
        
        // ADD GRAPHING MODE SO THAT SETTINGS INPUT DOES NOT GRAPH **maybe
        // fix ticks
        if (!in_settings && !x_setting && !y_setting && !centre_setting) // if not in settings use default prompt
        {
            settings.setString(intro_prompt);
        }

        sf::Event event;
        while(graph.pollEvent(event))
        {
            add_text = true;
            
            if(in_settings) // maybe if?
            {
                while (graph.pollEvent(event))
                {
                    if (event.text.unicode == '1')
                    {
                        settings.setString("Enter new xscale: ");
                        in_settings = false;
                        x_setting = true;
                        add_text = false;
                    }
                    if (event.text.unicode == '2')
                    {
                        settings.setString("Enter new yscale: ");
                        in_settings = false;
                        y_setting = true;
                        add_text = false;
                        
                    }
                    if (event.text.unicode == '3')
                    {
                        settings.setString("Enter coordinates of new centre in comma seperated form e.g. 2,3 : ");
                        in_settings = false;
                        centre_setting = true;
                        add_text = false;
                        
                    }
                    if (event.text.unicode == '4') // exit
                    {
                        in_settings = false;
                        settings.setString("");
                        add_text = false;
                        
                    }
                    graph.display();
                }
            }

            if(input.toAnsiString() == "settings")
            {
                if(sf::Keyboard::isKeyPressed(sf::Keyboard::Enter))
                {
                    in_settings = true;
                    input.clear();
                    expression.setString(input);
                    settings.setString("Press 1 to change xscale, 2 for yscale, 3 to change the plot's centre, and 4 to exit.");
                        
                }
            }
            if(x_setting && sf::Keyboard::isKeyPressed(sf::Keyboard::Enter))
            {
                x_setting = false;
                xscale = (double)stoi(input.toAnsiString());
                input.clear();
                expression.setString(input);
                settings.setString(input);
                
                
            }
            if(y_setting && sf::Keyboard::isKeyPressed(sf::Keyboard::Enter))
            {
                y_setting = false;
                yscale = (double)stoi(input.toAnsiString());
                input.clear();
                expression.setString(input);
                settings.setString(input);
                
            }
            if(centre_setting && sf::Keyboard::isKeyPressed(sf::Keyboard::Enter))
            {
                centre_setting = false;
                int comma_pos = input.toAnsiString().find(',');
                x_centre = (double)stoi(input.toAnsiString().substr(0, comma_pos));
                y_centre = (double)stoi(input.toAnsiString().substr(comma_pos + 1));
                //xscale = stoi(input.toAnsiString()); change for vertex
                input.clear();
                expression.setString(input);
                settings.setString(input);
                
                
            }
            if(event.type == sf::Event::MouseWheelScrolled) //  zooming with mousewheel
            {
                if(event.mouseWheelScroll.delta < 0)
                {
                    xscale = xscale * 1.25;
                    yscale = yscale * 1.25;
                }
                else if(event.mouseWheelScroll.delta > 0)
                {
                    xscale = xscale * 0.8;
                    yscale = yscale * 0.8;
                }
            }
            if(event.type == sf::Event::Closed)
                graph.close();
            if(event.type == sf::Event::KeyPressed && input.getSize() > 0)
            {
                if(sf::Keyboard::isKeyPressed(sf::Keyboard::Delete)) // if delete is pressed
                {
                    input.erase(input.getSize()-1, 1); // delete last character
                    expression.setString(input);
                }
            }
            if(event.type == sf::Event::TextEntered && add_text)
            {
                if(event.text.unicode == 8 && input.getSize() > 0) // if backspace is pressed and size is not 0
                {
                    input.erase(input.getSize()-1, 1); // delete last character
                    expression.setString(input);
                }
                else if(event.text.unicode == 8 && input.getSize() == 0) // if backspace is pressed and size is 0
                {
                    expression.setString(input);
                }
                
                if(event.text.unicode >= 32 && event.text.unicode <=122)  // else add the text to the string // check
                {   
                    input += event.text.unicode;
                    expression.setString(input);
                }
            }
            
        }
        graph.draw(settings); // draws prompting messages

        graph.display();
        
        
    }
    delete[] outputs;
    return 0;
}