#pragma once
#include <SFML/Graphics.hpp>
#include <iostream>
class Entity
{
public:
	sf::Vector2f position;
	sf::Vector2f direction = {1.0f, 0.4f};

	// TEMP
	sf::CircleShape shape{20.f};

	Entity(sf::Vector2f pos)
	{
		position = pos;
		// Center the origin so the position matches the middle of the shape
		shape.setOrigin({20.f, 20.f});
		shape.setPosition(pos);
		shape.setFillColor(sf::Color::Cyan);
	}

	sf::Vector2f getPosition() const { return shape.getPosition(); }
};

inline sf::Vector2f reflect(sf::Vector2f d, sf::Vector2f n)
{
	return d - 2.f * d.dot(n) * n;
};

class Bullet
{
public:
	Bullet(Entity *owner, sf::Vector2f direction, float scale, float speed, sf::Color color);
	~Bullet();
	void Bounce(sf::Vector2f normal);
	void update(float dt);
	void draw(sf::RenderWindow &window);

protected:
	Entity *owner;
	float speedBase;
	float speedCurrent;
	int damage;
	int bounceMax;
	int bounceCount;
	float scale;
	float speedMultiplier;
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