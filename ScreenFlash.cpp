#include "ScreenFlash.h"
#include <SFML//Graphics/Color.hpp>
#include <algorithm>

float ScreenFlash::_flashCountdown = 0.f;
float ScreenFlash::_flashDuration = 0.f;
sf::Color ScreenFlash::_flashColor;
sf::RectangleShape ScreenFlash::_rectShape;

void ScreenFlash::Init()
{
	_flashColor.a = 0;
	_rectShape.setPosition({ 0.f, 0.f });
	_rectShape.setFillColor(_flashColor);
}

void ScreenFlash::Update(float dt)
{
	if (_flashCountdown > 0.f)
	{
		_flashCountdown -= dt;
		float percent = _flashCountdown / _flashDuration;
		percent = std::clamp(percent, 0.f, 1.f);
		_flashColor.a = static_cast<std::uint8_t>(percent * 255.f);
	}
	else
	{
		_flashColor.a = 0;
	}

	_rectShape.setFillColor(_flashColor);
}

void ScreenFlash::Draw(sf::RenderWindow& window)
{
	float windowWidth = static_cast<float>(window.getSize().x);
	float windowHeight = static_cast<float>(window.getSize().y);
	_rectShape.setSize({windowWidth, windowHeight});
	window.draw(_rectShape);
}

void ScreenFlash::FlashStart(float duration, sf::Color color)
{
	_flashDuration = duration;
	_flashCountdown = duration;
	_flashColor = color;
}
