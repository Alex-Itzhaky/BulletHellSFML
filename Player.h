#pragma once
#include <SFML/Graphics.hpp>
#include "Entity.h"

class Player

{
public:

	Player();

	sf::ConvexShape shape;
	sf::Vector2f position;
	sf::Vector2f velocity;

	float speed = 600.f;
	float acceleration = 3600.f;
	float scale = 30.f;

	void movePlayer(float deltaTime);
	void pointAtMouse(sf::RenderWindow& window);
	void drawPlayer(sf::ConvexShape shape, sf::RenderWindow& window);
};