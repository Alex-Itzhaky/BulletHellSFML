#pragma once
#include <SFML/Graphics.hpp>
#include "Collision.h"

class Bullet;

enum class ShieldSide { Top, Bottom, Left, Right };

class Shield : public ICollidable
{
public:
	Shield(ShieldSide side, sf::Vector2f ownerCenter, float ownerRadius,
		float length, float thickness, float gap, bool isBouncy = false);
	~Shield();

	Collider* GetCollider() override;
	void OnCollisionEnter();
	void Draw(sf::RenderWindow& window);
	bool IsBroken() const;
	bool IsBouncy() const;
	void DrawDebugCollider(sf::RenderWindow& window);
	void Break();

private:

	sf::RectangleShape _shape;
	RectangleCollider _collider;
	bool _isBroken = false;
	bool _isBouncy = false;
};