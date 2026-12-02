#pragma once
#include <SFML/Graphics.hpp>

class Collider
{
public:
	sf::Vector2f GetOrigin();
	virtual bool IsColliding(Collider* collision) = 0;
protected:
	sf::Vector2f _origin;
};

class CircleCollider final : public Collider
{
public:
	CircleCollider(float r, sf::Vector2f center);
	bool IsColliding(Collider* collision) override;
	float GetRadius();
private:
	float _radius;
};

class RectangleCollider final : public Collider
{
public:
	RectangleCollider(sf::Vector2f center, float width, float height);
	bool IsColliding(Collider* collision) override;
	float GetWidth();
	float GetHeight();
private:
	float _width;
	float _height;
};

class ICollidable
{
public:
	virtual Collider* GetCollider() = 0;
};



