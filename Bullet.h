#pragma once
#include <SFML/Graphics.hpp>
class Entity;

class Bullet
{
public:
	Bullet(Entity *owner, sf::Vector2f direction, float speed, sf::Color color);
	void update(float dt);
	void draw(sf::RenderWindow &window);

protected:
	Entity *owner;
	float speed;
	int damage;
	int bounceCount;
	bool isAlive;
	sf::Color color = sf::Color::White;
	sf::Vector2f position;
	sf::Vector2f direction;

	sf::CircleShape shape{5.f};
};

// Plus tard vvvv
// class UltraBullet : public Bullet
// {
// public:
// 	UltraBullet(Entity *owner, sf::Vector2f direction, float bounceCount, sf::Color color);

// protected:
// 	int bounceCount;
// 	int damage = 2;
// 	int penetrationCount = 2;
// 	float speedMultiplier = 2.0f;
// };