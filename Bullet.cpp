#include "Bullet.h"
#include "Entity.h"

Bullet::Bullet(sf::Vector2f direction, float scale, float speed, sf::Color color = sf::Color::White)
	: speedBase(speed), scale(scale), shape(scale), damage(1), bounceMax(4), bounceCount(0), color(color),
	_facingDir(direction), _position(sf::Vector2f(0,0)), isAlive(true), speedMultiplier(0.5f), owner(nullptr), speedCurrent(0)
{
	speedCurrent = speedBase * (1 + (speedMultiplier * bounceMax));
	shape.setOrigin(shape.getGeometricCenter());
	shape.setRadius(scale);
	shape.setFillColor(color);
	shape.setPosition(_position);
}
Bullet::~Bullet()
{
}

void Bullet::SetOwner(Entity *NewOwner)
{
	owner = NewOwner;
	_position = owner->GetPosition();
};

void Bullet::Bounce(sf::Vector2f normal)
{
	// _facingDir = reflect(_facingDir, normal);
	// bounceMax--;
	if (bounceMax > 0)
	{
		bounceCount++;
		speedCurrent = speedBase * (1 + (speedMultiplier * bounceCount));
		std::cout << "Current speed : " << speedCurrent << " / current multiplier : " << (1 + (speedMultiplier * bounceCount)) << std::endl;
	}
	else
	{
		isAlive = false;
	}
};

void Bullet::update(float dt)
{
	float r = shape.getRadius();
	const float boxWidth = 1280.f;
	const float boxHeight = 720.f;

	if (bounceCount >= 0)
	{
		std::cout << "Collided" << std::endl;
	}

	if (_position.x - r < 0.f)
	{
		_position.x = r;
		Bounce({1.f, 0.f});
	} // LEFT
	else if (_position.x + r > boxWidth)
	{
		_position.x = boxWidth - r;
		Bounce({-1.f, 0.f});
	} // RIGHT

	if (_position.y - r < 0.f)
	{
		_position.y = r;
		Bounce({0.f, 1.f});
	} // UP
	else if (_position.y + r > boxHeight)
	{
		_position.y = boxHeight - r;
		Bounce({0.f, -1.f});
	} // DOWN

	if (bounceMax >= 0)
	{
		_position += speedBase * _facingDir * dt;
		shape.setPosition(_position);
	}
};

void Bullet::draw(sf::RenderWindow &window)
{
	window.draw(shape);
}

// UltraBullet::UltraBullet(Entity *owner, sf::Vector2f direction, int bounceCount = 12, sf::Color color = sf::Color::Red)
// 	: Bullet(owner, direction, 0.0f, 0, color), bounceCount(bounceCount)
// {
// 	speed *= speedMultiplier;
// }