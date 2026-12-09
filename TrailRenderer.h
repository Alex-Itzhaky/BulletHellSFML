#pragma once
#include <list>
#include <SFML/Graphics.hpp>
class TrailRenderer
{
public:
	TrailRenderer(int pointCount, sf::CircleShape& baseObject);
	void Init();
	void Update(float dt);
	void Draw(sf::RenderWindow& window);
	void Play();
	void Stop();
private:
	std::list<sf::Vector2f> _trailPositions;
	std::list<sf::CircleShape> _shapes;

	sf::CircleShape& _baseObject;
	float _timer = 0.f;
	float _intervalDuration = 0.016f;
	int _pointCount;
	bool _isPlaying = true;
};

