#include <iostream>
#include "Player.h"

Player::Player()
{
	
	playerShape.setPointCount(3);
	
	playerShape.setPoint(0, sf::Vector2f(-scale * 0.5f, scale * 0.8f));
	playerShape.setPoint(1, sf::Vector2f(scale, 0.f));
	playerShape.setPoint(2, sf::Vector2f(-scale * 0.5f,-scale * 0.8f));

	/*playerShape.setOrigin(playerShape.getGeometricCenter());*/

	playerShape.setFillColor(sf::Color(255, 255, 255));

	playerPosition = sf::Vector2f(300, 400);
	playerShape.setPosition(playerPosition);

}

void Player::movePlayer(float deltaTime)
{
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Z))
	{
		playerPosition.y -= speed * deltaTime;
	}
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S))
	{
		playerPosition.y += speed * deltaTime;
	}
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D))
	{
		playerPosition.x += speed * deltaTime;
	}
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Q))
	{
		playerPosition.x -= speed * deltaTime;
	}
	if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Left))
	{
		//add Shoot
	}

	playerShape.setPosition(playerPosition + playerShape.getGeometricCenter());
}

void Player::pointAtMouse(sf::RenderWindow& window)
{
	sf::Vector2f mousePos = static_cast<sf::Vector2f>(sf::Mouse::getPosition(window));
	sf::Vector2f playerToMouseVector = mousePos - playerPosition;

	float orientationAngle = atan2(playerToMouseVector.y, playerToMouseVector.x);
	playerShape.setRotation(sf::radians(orientationAngle));
}

void Player::drawPlayer(sf::ConvexShape shape, sf::RenderWindow& window)
{
	window.draw(playerShape);
}