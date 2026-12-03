#include "Bullet.h"

Bullet::Bullet(Entity *owner, sf::Vector2f direction, float speed, sf::Color color = sf::Color::White)
	: speed(speed), damage(1), bounceCount(4), color(color), owner(owner), direction(direction), position(owner->GetPosition()), isAlive(true)
{
	shape.setFillColor(color);
	shape.setPosition(position);
}

void Bullet::update(float dt)
{
	if (bounceCount >= 0)
	{
		position += speed * direction * dt;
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