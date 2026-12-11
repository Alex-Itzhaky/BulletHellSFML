#include "TrailRenderer.h"
#include <iostream>

TrailRenderer::TrailRenderer(int pointCount, sf::CircleShape &baseObject, sf::Color color)
	: _pointCount(pointCount), _baseObject(baseObject), _color(color)
{
}

void TrailRenderer::Init()
{
	sf::Color color = _baseObject.getFillColor();
	for (int i = 0; i < _pointCount; i++)
	{
		
		//std::cout << static_cast<int>(color.a) << '\n';
		sf::CircleShape shape(_baseObject.getRadius());
		shape.setFillColor(_color);
		shape.setPosition({-10000, -10000});
		_shapes.push_back(shape);
	}

	for (const auto &s : _shapes)
	{
		// std::cout << "Alpha: " << s.getFillColor().a << '\n';
	}
}

void TrailRenderer::Update(float dt)
{
	if (!_isPlaying)
		return;

	_timer += dt;
	if (_timer > _intervalDuration)
	{
		_timer = 0.f;
		if (_trailPositions.size() >= _pointCount)
		{
			_trailPositions.pop_back();
		}
		_trailPositions.push_front(_baseObject.getPosition());

		std::list<sf::CircleShape>::iterator shapeIt = _shapes.begin();
		auto posIt = _trailPositions.begin();
		int counter = 0;
		while (shapeIt != _shapes.end())
		{
			if (posIt != _trailPositions.end())
			{
				int factor = (1.f - (counter / (float)(_pointCount - 1))) * 255;
				sf::Color color = shapeIt->getFillColor();
				color.a = static_cast<std::uint8_t>(factor);
				shapeIt->setPosition(*posIt);	
				shapeIt->setFillColor(color);
				posIt++;
			}
			else 
			{
				sf::Color color = shapeIt->getFillColor();
				color.a = 0;
				shapeIt->setFillColor(color);
			}
			shapeIt++;
			counter++;
		}
	}
}

void TrailRenderer::Draw(sf::RenderWindow &window)
{
	if (!_isPlaying)
		return;
	for (const auto &s : _shapes)
	{
		window.draw(s);
	}
}

void TrailRenderer::Play()
{
	_isPlaying = true;
}

void TrailRenderer::Stop()
{
	_isPlaying = false;
}
