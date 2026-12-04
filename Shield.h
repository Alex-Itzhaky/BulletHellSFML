#pragma once
#include <SFML/Graphics.hpp>
#include "Collision.h"

class Bullet;

enum class ShieldSide { Top, Bottom, Left, Right };

class Shield : public ICollidable
{
public:
	Shield(ShieldSide side, sf::Vector2f ownerCenter, float ownerRadius,
		float length, float thickness, float gap);

	Collider* GetCollider() override;
	void OnBulletHit(Bullet& bullet);
	void Draw(sf::RenderWindow& window);
	bool IsBroken() const;

private:
	void Break();

	sf::RectangleShape _shape;
	RectangleCollider _collider;
	bool _isBroken = false;
};