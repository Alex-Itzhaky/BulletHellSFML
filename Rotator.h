#pragma once
#include <SFML/Graphics.hpp>

class Rotator
{
public:
	Rotator(float turnSpeed = 0.f, sf::Vector2f startDirection = { 1.f, 0.f });
	
	void LookAt(sf::Vector2f position, sf::Vector2f target, float dt);

	float GetAngle();
	sf::Vector2f GetFacingDirection() const;

private:
	sf::Angle _angle = sf::degrees(0.f);
	float _turnSpeed;
};

