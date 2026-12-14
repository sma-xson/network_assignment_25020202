
#include "Game.h"
#include "Tile.h"
#include <iostream>

enum GameState game_state;

Game::Game(sf::RenderWindow& game_window)
  : window(game_window)
{
  
}

Game::~Game()
{
    
}

bool Game::init()
{
    board = std::make_shared<Board>(window);
    board->init();   

    

    if (!font.openFromFile("../Data/Fonts/open-sans/OpenSans-Regular.ttf"))
    {
        std::cout << "Font Error \n"
            << std::endl;
    }

    client_select.setString("Join Game");
    client_select.setCharacterSize(75);
    client_select.setFillColor(sf::Color(255, 255, 255, 255));
    client_select.setPosition({ 850, 250 });

    server_select.setString("Host Game");
    server_select.setCharacterSize(75);
    server_select.setFillColor(sf::Color(255, 255, 255, 255));
    server_select.setPosition({ 840, 450 });


    return true;
}

void Game::update(float dt)
{

}

void Game::render()
{

    if (game_state == MENU)
    {
        board->render();

        window.draw(client_select);
        window.draw(server_select);
    }

    if (game_state == GAME)
    {
        board->render();
    }
    
    
}

void Game::mouseButtonPressed(const sf::Event::MouseButtonPressed* event)
{
    if (game_state == MENU)
    {
        if (server_select.getGlobalBounds().contains(sf::Vector2f(event->position)))
        {
            game_state = GAME;
            std::cout << "Creating server" << std::endl;
            server = std::make_unique<Server>();
            server->init();
            server->run();
        }
        else if (client_select.getGlobalBounds().contains(sf::Vector2f(event->position)))
        {
            game_state = GAME;
            std::cout << "Attempting to connect to server" << std::endl;
            client = std::make_unique<Client>();
            client->connect();
            client->run();
        }
    }

    board->mouseButtonPressed(event);
}

void Game::mouseButtonReleased(const sf::Event::MouseButtonReleased* event)
{
    board->mouseButtonReleased(event);    
}

void Game::keyPressed(const sf::Event::KeyPressed* event)
{

}

void Game::keyReleased(const sf::Event::KeyReleased* event)
{

}

void Game::mouseMoved(const sf::Event::MouseMoved* event)
{
    board->mouseMoved(event);
}




