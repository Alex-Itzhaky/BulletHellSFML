#pragma once
#include <memory>
#include "Collision.h"
#include "Shoot.h"
#include "Bullet.h"
#include "Rotator.h"
#include "BulletType.h"

class IDamageable
{
public:
	virtual void Kill() = 0;
};

class Entity : public ICollidable, public IDamageable
{
public:
	Collider* GetCollider() override;
	sf::Vector2f GetDirection() const;
	sf::Vector2f GetPosition() const;
	float GetSize() const;
	void SetPosition(sf::Vector2f pos);

	virtual void Kill();
	bool IsAlive();

	virtual void Update(float dt) = 0;
	virtual void Draw(sf::RenderWindow& window);

protected:
	Entity(sf::Vector2f startPosition, sf::Vector2f startDirection, float size, sf::Color color,
		BulletType toShoot, float firerate, float cooldown, int bulletsPerBurst, float turnSpeed = 0.f);
	virtual ~Entity() = default;

	void FaceTowards(sf::Vector2f target, float dt);

	sf::CircleShape _shape;
	CircleCollider _collider;
	Rotator _rotator;
	Shoot _shoot;
	bool _isAlive = true;
};

