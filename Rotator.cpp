#include "Rotator.h"
#include <cmath>
#include <algorithm>

namespace
{
	constexpr float Pi = 3.14159265358979f;
	constexpr float RadToDeg = 180.f / Pi;
	constexpr float DegToRad = Pi / 180.f;
}

Rotator::Rotator(float turnSpeed, sf::Vector2f startDirection)
	: _turnSpeed(turnSpeed)
{
	if (startDirection.x != 0.f || startDirection.y != 0.f)
		_angle = std::atan2(startDirection.y, startDirection.x) * RadToDeg;
}

void Rotator::LookAt(sf::Vector2f position, sf::Vector2f target, float dt)
{
	sf::Vector2f dir = target - position;

	if (dir.x * dir.x + dir.y * dir.y < 0.0001f)
		return;

	float desired = std::atan2(dir.y, dir.x) * RadToDeg;

	if (_turnSpeed <= 0.f)
	{
		_angle = desired;
		return;
	}

	float diff = desired - _angle;
	while (diff > 180.f)  diff -= 360.f;
	while (diff < -180.f) diff += 360.f;

	float maxStep = _turnSpeed * dt;
	_angle += std::clamp(diff, -maxStep, maxStep);

	while (_angle > 180.f)  _angle -= 360.f;
	while (_angle < -180.f) _angle += 360.f;
}

float Rotator::GetAngle()
{
	return _angle;
}

sf::Vector2f Rotator::GetFacingDirection() const
{
	float rad = _angle * DegToRad;
	return { std::cos(rad), std::sin(rad) };
}
