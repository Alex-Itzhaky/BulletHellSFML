#pragma once
#include "Collision.h"
class Shoot{};
class IDamageable
{
public:
	virtual void Kill() = 0;
};

class Entity : public ICollidable, IDamageable
{
public:
	Shoot shoot;
	Collider* GetCollider() override;
	void Kill() override;
protected:
	CircleCollider _collider;
	sf::Vector2f _position;
	sf::Vector2f _facingDir;
};

