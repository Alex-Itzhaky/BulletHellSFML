#pragma once
#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/Graphics/RenderWindow.hpp>
class ScreenFlash
{
public:
	static void Init();
	static void Update(float dt);
	static void Draw(sf::RenderWindow& window);
	static void FlashStart(float duration, sf::Color color);
private:
	static float _flashDuration;
	static float _flashCountdown;
	static sf::Color _flashColor;
	static sf::RectangleShape _rectShape;
};

