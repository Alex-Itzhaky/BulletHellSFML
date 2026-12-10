#include "Shield.h"
#include "bullet.h"
#include "CollisionManager.h"

namespace
{
	bool IsHorizontal(ShieldSide side)
	{
		return side == ShieldSide::Top || side == ShieldSide::Bottom;
	}

	sf::Vector2f SideDirection(ShieldSide side)
	{
		switch (side)
		{
		case ShieldSide::Top:    
			return { 0.f, -1.f };
		case ShieldSide::Bottom: 
			return { 0.f,  1.f };
		case ShieldSide::Left:   
			return { -1.f, 0.f };
		default:                 
			return { 1.f,  0.f };
		}
	}
}

Shield::Shield(ShieldSide side, sf::Vector2f ownerCenter, float ownerRadius,
	float length, float thickness, float gap, bool isBouncy) :
	_collider(ownerCenter + SideDirection(side) * (ownerRadius + gap + thickness / 2.f),
		IsHorizontal(side) ? length : thickness,
		IsHorizontal(side) ? thickness : length),
	_isBouncy(isBouncy)
{
	sf::Vector2f size{ _collider.GetWidth(), _collider.GetHeight() };
	_shape.setSize(size);
	_shape.setOrigin(size / 2.f);
	_shape.setPosition(_collider.GetOrigin());
	_shape.setFillColor(sf::Color(150, 150, 150));

}

Shield::~Shield()
{
	CollisionManager::GetInstance().Unregister(this);
}

Collider* Shield::GetCollider() { return &_collider; }

void Shield::OnCollisionEnter()
{
	if (_isBroken)
		return;

	std::list<Bullet*> collisions = CollisionManager::GetInstance().GetCollisionsOfType<Bullet>(this);

	for (Bullet* b : collisions)
	{
		if (dynamic_cast<UltraBullet*>(b))
		{
			_isBroken = true;
		}
		else
		{
			if (b->IsBulletFromPlayer())
			{
			b->~Bullet();
			std::cout << "Plus de shield" << '\n';
			}
		}
	}
}

void Shield::Break()
{
	_isBroken = true;
}

bool Shield::IsBroken() const
{
	return _isBroken;
}

bool Shield::IsBouncy() const
{
	return _isBouncy;
}

void Shield::Draw(sf::RenderWindow& window)
{
	if (_isBroken)
		return;

	window.draw(_shape);
}
void Shield::DrawDebugCollider(sf::RenderWindow& window)
{
	sf::Vector2f size{ _collider.GetWidth(), _collider.GetHeight() };

	sf::RectangleShape debug(size);
	debug.setOrigin(size / 2.f);
	debug.setPosition(_collider.GetOrigin());
	debug.setFillColor(sf::Color::Transparent);
	debug.setOutlineColor(_isBroken ? sf::Color::Red : sf::Color::Green);
	debug.setOutlineThickness(2.f);
	window.draw(debug);
}
