
#pragma once

#include <SFML/Graphics.hpp>
#include "Board.h"
#include "Client.h"
#include "Server.h"

enum GameState
{
	MENU,
	GAME
};

class Game
{
 public:
	Game(sf::RenderWindow& window);
	~Game();
	bool init();
	void update(float dt);
	void render();
	void mouseButtonPressed(const sf::Event::MouseButtonPressed* event);
	void mouseButtonReleased(const sf::Event::MouseButtonReleased* event);
	void keyPressed(const sf::Event::KeyPressed* event);
	void keyReleased(const sf::Event::KeyReleased* event);
	void mouseMoved(const sf::Event::MouseMoved* event);

 private:
	sf::RenderWindow& window;

	sf::Font font;

	sf::Text client_select = sf::Text(font);
	sf::Text server_select = sf::Text(font);

	std::shared_ptr<Board> board;

	std::unique_ptr<Client> client;
	std::unique_ptr<Server> server;
};

