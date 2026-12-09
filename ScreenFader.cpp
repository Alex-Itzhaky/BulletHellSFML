#include "ScreenFader.h"
#include <algorithm>

float ScreenFader::_fadeDuration = 0.f;
float ScreenFader::_fadeTimer = 0.f;
sf::Color ScreenFader::_fadeColor;
sf::RectangleShape ScreenFader::_rectShape;
FadeState ScreenFader::_fadeState = FadeState::FadeOut;


void ScreenFader::Init()
{
	_fadeState = FadeState::FadeOut;
	_fadeColor.a = 0;
	_rectShape.setPosition({ 0.f, 0.f });
	_rectShape.setFillColor(_fadeColor);
}

void ScreenFader::Update(float dt)
{
	switch (_fadeState)
	{
	case FadeState::FadeIn:
		if (_fadeTimer < _fadeDuration)
		{
			_fadeTimer += dt;
			float percent = 1.f - (_fadeTimer / _fadeDuration);
			percent = std::clamp(percent, 0.f, 1.f);
			_fadeColor.a = static_cast<std::uint8_t>(percent * 255.f);
		}
		else
		{
			_fadeColor.a = 255;
		}
		break;
	case FadeState::FadeOut:
		if (_fadeTimer < _fadeDuration)
		{
			_fadeTimer += dt;
			float percent = _fadeTimer / _fadeDuration;
			percent = std::clamp(percent, 0.f, 1.f);
			_fadeColor.a = static_cast<std::uint8_t>(percent * 255.f);
		}
		else 
		{
			_fadeColor.a = 0;
		}
		break;
	default:
		break;
	}

	_rectShape.setFillColor(_fadeColor);
}

void ScreenFader::Draw(sf::RenderWindow& window)
{
	float windowWidth = static_cast<float>(window.getSize().x);
	float windowHeight = static_cast<float>(window.getSize().y);
	_rectShape.setSize({ windowWidth, windowHeight });
	window.draw(_rectShape);
}

void ScreenFader::FadeIn(float duration, sf::Color color)
{
	_fadeTimer = 0.f;
	_fadeDuration = duration;
	_fadeColor = color;
	_fadeState = FadeState::FadeIn;
}

void ScreenFader::FadeOut(float duration)
{
	_fadeTimer = 0.f;
	_fadeDuration = duration;
	_fadeState = FadeState::FadeOut;
}


