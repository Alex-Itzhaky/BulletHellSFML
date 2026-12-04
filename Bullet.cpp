#include "Bullet.h"

Bullet::Bullet(Entity *owner, sf::Vector2f direction, float scale, float speed, sf::Color color = sf::Color::White)
	: speedBase(speed), scale(scale), shape(scale), damage(1), bounceMax(4), color(color), owner(owner), direction(direction), position(owner->GetPosition()), isAlive(true), speedMultiplier(0.5f)
{
	speedCurrent = speedBase * (1 + (speedMultiplier * bounceCount));
	shape.setOrigin(shape.getGeometricCenter());
	shape.setRadius(scale);
	shape.setFillColor(color);
	shape.setPosition(position);
}
Bullet::~Bullet()
{
}

void Bullet::Bounce(sf::Vector2f normal)
{
	direction = reflect(direction, normal);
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
	float boxSize = 800.f; // TEMP VALUE

	if (_col.IsColliding(owner->GetCollider()))
	{
		std::cout << "Collided" << std::endl;
	}

	if (position.x - r < 0.f)
	{
		position.x = r;
		Bounce({1.f, 0.f});
	} // LEFT
	else if (position.x + r > boxSize)
	{
		position.x = boxSize - r;
		Bounce({-1.f, 0.f});
	} // RIGHT

	if (position.y - r < 0.f)
	{
		position.y = r;
		Bounce({0.f, 1.f});
	} // UP
	else if (position.y + r > boxSize)
	{
		position.y = boxSize - r;
		Bounce({0.f, -1.f});
	} // DOWN

	if (bounceMax >= 0)
	{
		position += speedCurrent * direction * dt;
		shape.setPosition(position);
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