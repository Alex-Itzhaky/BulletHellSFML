#pragma once
#include <SFML/Graphics.hpp>
#include <iostream>
#include "Collision.h"

//class Entity;

// class Entity
//{
// public:
//	sf::Vector2f position;
//	sf::Vector2f direction = {1.0f, 1.0f};
//
//	// TEMP
//	sf::CircleShape shape{20.f};
//
//	Entity(sf::Vector2f pos)
//	{
//		position = pos;
//		// Center the origin so the position matches the middle of the shape
//		shape.setOrigin({20.f, 20.f});
//		shape.setPosition(pos);
//		shape.setFillColor(sf::Color::Cyan);
//	}
//
//	sf::Vector2f getPosition() const { return shape.getPosition(); }
// };

class Bullet : public ICollidable
{
public:
	virtual ~Bullet();
	Bullet(sf::Vector2f pos, sf::Vector2f direction, float scale, float speed, sf::Color color = sf::Color::White, bool isPlayer = false);
	void update(float dt);
	void draw(sf::RenderWindow& window);
	//void SetOwner(Entity *NewOwner);
	void Bounce(sf::Vector2f normal);
	bool IsBulletFromPlayer();
	void SetPosition(sf::Vector2f pos);
	bool IsAlive() const;
	void KillBullet();
	Collider* GetCollider() override;
	void HandleCollisions();
	// sf::Vector2f getPosition() const { return shape.getPosition(); }

protected:
	bool isFromPlayer = false;
	float speedBase;
	float speedCurrent;
	float speedMultiplier;
	float scale;
	int damage;
	int bounceMax;
	int bounceCount;
	bool isAlive;
	sf::Color color = sf::Color::White;
	sf::Vector2f _position;
	sf::Vector2f _facingDir;

	CircleCollider _col{scale, _position};
	sf::CircleShape shape;
};

//Placeholder
class UltraBullet : public Bullet 
{
public:
	UltraBullet(sf::Vector2f pos, sf::Vector2f direction, float scale, float speed, sf::Color color)
		: Bullet(pos, direction, scale, speed, color, true) {
	}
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