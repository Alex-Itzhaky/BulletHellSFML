#pragma once
#include <SFML//Graphics//RenderWindow.hpp>
#include <SFML/Graphics//Color.hpp>
#include <SFML/Graphics/RectangleShape.hpp>

enum  class FadeState : std::uint8_t
{
	FadeIn,
	FadeOut,
};

class ScreenFader
{
public:
	static void Init();
	static void Update(float dt);
	static void Draw(sf::RenderWindow& window);
	static void FadeIn(float duration, sf::Color color);
	static void FadeOut(float duration);
private:
	static float _fadeDuration;
	static float _fadeTimer;
	static sf::Color _fadeColor;
	static sf::RectangleShape _rectShape;
	static FadeState _fadeState;
};

