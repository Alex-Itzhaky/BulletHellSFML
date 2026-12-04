#pragma once
#include "Collision.h"
#include <SFML/Graphics.hpp>

class Shoot
{
};

class IDamageable
{
public:
	virtual void Kill() = 0;
};

class Entity : public ICollidable, public IDamageable
{
public:
	Shoot shoot;
	Collider *GetCollider() override;
	void Kill() override;

	// TEMP
	sf::CircleShape shape{20.f};

	Entity(sf::Vector2f pos);
	sf::Vector2f GetPosition();
	sf::Vector2f GetFacingDir();

protected:
	CircleCollider _collider;
	sf::Vector2f _position;
	sf::Vector2f _facingDir;
};