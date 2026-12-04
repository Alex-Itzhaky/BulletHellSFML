#include "Shield.h"
#include "bullet.h"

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
	float length, float thickness, float gap) :
	_collider(ownerCenter + SideDirection(side) * (ownerRadius + gap + thickness / 2.f),
		IsHorizontal(side) ? length : thickness,
		IsHorizontal(side) ? thickness : length)
{
	sf::Vector2f size{ _collider.GetWidth(), _collider.GetHeight() };
	_shape.setSize(size);
	_shape.setOrigin(size / 2.f);
	_shape.setPosition(_collider.GetOrigin());
	_shape.setFillColor(sf::Color(150, 150, 150));
}

Collider* Shield::GetCollider() { return &_collider; }

void Shield::OnBulletHit(Bullet& bullet)
{
	if (_isBroken)
		return;

	//Placeholder en attendant de voir l'implémentation de bullet ^^
	//switch (bullet.GetType())
	//{
	//case BulletType::Regular:
	//	bullet.Destroy();
	//	break;
	//case BulletType::Ultraball:
	//	Break();
	//	break;
	//}
}

void Shield::Break()
{
	_isBroken = true;
}

bool Shield::IsBroken() const
{
	return _isBroken;
}

void Shield::Draw(sf::RenderWindow& window)
{
	if (_isBroken)
		return;

	window.draw(_shape);
}