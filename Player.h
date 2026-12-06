#pragma once
#include <SFML/Graphics.hpp>
#include "Collision.h"

class Player : public ICollidable
{
private:
	
public:

	Player();
	Player(const Player&) = delete;
	Player& operator=(const Player&) = delete;

	sf::ConvexShape shape;
	sf::Vector2f position;
	sf::Vector2f velocity;


	float speed = 600.f;
	float acceleration = 3600.f;
	float scale = 30.f;
	CircleCollider _collider;

	sf::Vector2f GetPosition();
	Collider* GetCollider() override;

	void movePlayer(float deltaTime);
	void pointAtMouse(sf::RenderWindow& window);
	void drawPlayer(sf::ConvexShape shape, sf::RenderWindow& window);
	void KillPlayer();

	void drawDebugCollider(sf::RenderWindow& window);
};