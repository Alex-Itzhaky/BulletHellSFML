#pragma once
#include <SFML/Graphics.hpp>
#include "Entity.h"

class Player

{
public:

	Player();

	sf::ConvexShape playerShape;
	sf::Vector2f playerPosition;

	float speed = 300.f;
	float scale = 30.f;

	void movePlayer(float deltaTime);
	void pointAtMouse(sf::RenderWindow& window);
	void drawPlayer(sf::ConvexShape shape, sf::RenderWindow& window);
};