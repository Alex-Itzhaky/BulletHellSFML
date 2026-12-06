#include <iostream>
#include "CollisionManager.h"
#include "Player.h"
#include "Bullet.h"
#include <list>

Player::Player() : _collider(scale * 0.48f, position)
{
	
	shape.setPointCount(3);
	
	shape.setPoint(0, sf::Vector2f(-scale * 0.5f, scale * 0.8f));
	shape.setPoint(1, sf::Vector2f(scale, 0.f));
	shape.setPoint(2, sf::Vector2f(-scale * 0.5f,-scale * 0.8f));

	shape.setOrigin(shape.getGeometricCenter());

	shape.setFillColor(sf::Color(255, 255, 255));

	position = sf::Vector2f(300, 400);
	velocity = { 0, 0 };
	shape.setPosition(position);
	_collider.SetOrigin(position);

	

	CollisionManager::GetInstance().Register(this);
}

sf::Vector2f Player::GetPosition()
{
	return position;
}

Collider* Player::GetCollider()
{
	return &_collider;
}

void Player::movePlayer(float deltaTime)
{
	sf::Vector2f direction;

	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Z))
	{
		direction.y--;
	}
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S))
	{
		direction.y++;
	}
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D))
	{
		direction.x++;
	}
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Q))
	{
		direction.x--;
	}
	if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Left))
	{
	}
	
	if (direction.length() > 0)
	{
		direction = direction.normalized();

		velocity += direction * acceleration * deltaTime;
		velocity = std::min(speed, velocity.length()) * velocity.normalized();
	}
	else if (velocity.length() > 0)
	{
		velocity = std::max(0.f, velocity.length() - (acceleration * deltaTime)) * velocity.normalized();
	}

	position += velocity * deltaTime;
	shape.setPosition(position);
	_collider.SetOrigin(position);
}

void Player::pointAtMouse(sf::RenderWindow& window)
{
	sf::Vector2f mousePos = static_cast<sf::Vector2f>(sf::Mouse::getPosition(window));
	sf::Vector2f playerToMouseVector = mousePos - position;

	float orientationAngle = atan2(playerToMouseVector.y, playerToMouseVector.x);
	shape.setRotation(sf::radians(orientationAngle));
}

void Player::drawPlayer(sf::ConvexShape shape, sf::RenderWindow& window)
{
	window.draw(shape);
}

void Player::KillPlayer()
{
	std::list<Bullet*> collisions = CollisionManager::GetInstance().GetCollisionsOfType<Bullet>(this);

	if (collisions.empty())
	{
		return;
	}

	for (Bullet* b : collisions)
	{
		if (!b->IsBulletFromPlayer())
		{
			//std::cout << "Aie" << '\n';
		}
	}
}

void Player::drawDebugCollider(sf::RenderWindow& window)
{
	float r = _collider.GetRadius();
	sf::CircleShape debug(r);
	debug.setOrigin({ r, r });
	debug.setPosition(_collider.GetOrigin());
	debug.setFillColor(sf::Color::Transparent);
	debug.setOutlineColor(sf::Color::Green);
	debug.setOutlineThickness(1.f);
	window.draw(debug);
}
