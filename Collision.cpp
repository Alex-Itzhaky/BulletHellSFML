#include "Collision.h"

sf::Vector2f Collider::GetOrigin() { return _origin; }

void Collider::SetOrigin(sf::Vector2f origin)
{
	_origin = origin;
}

CircleCollider::CircleCollider(float r, sf::Vector2f origin) : _radius(r), Collider(origin){}

float CircleCollider::GetRadius() { return _radius; }

bool CircleCollider::IsColliding(Collider* collider)
{
	if (dynamic_cast<CircleCollider*>(collider) != nullptr)
	{
		return std::sqrt(std::pow(this->GetOrigin().x - collider->GetOrigin().x, 2) + std::pow(this->GetOrigin().y - collider->GetOrigin().y, 2))
			<= this->_radius + dynamic_cast<CircleCollider*>(collider)->GetRadius();
	}
	else if (RectangleCollider* rect = dynamic_cast<RectangleCollider*>(collider))
	{
		sf::Vector2f rectOrigin = rect->GetOrigin();
		float halfW = rect->GetWidth() / 2.f;
		float halfH = rect->GetHeight() / 2.f;

		float nearestX = std::max(rectOrigin.x - halfW, std::min(GetOrigin().x, rectOrigin.x + halfW));
		float nearestY = std::max(rectOrigin.y - halfH, std::min(GetOrigin().y, rectOrigin.y + halfH));

		float deltaX = GetOrigin().x - nearestX;
		float deltaY = GetOrigin().y - nearestY;

		return deltaX * deltaX + deltaY * deltaY <= _radius * _radius;
	}
	return false;
}

Collider::Collider(sf::Vector2f origin)
	:_origin(origin)
{
}

RectangleCollider::RectangleCollider(sf::Vector2f origin, float width, float height) : _width(width), _height(height), Collider(origin){}

float RectangleCollider::GetWidth() { return _width; }
float RectangleCollider::GetHeight() { return _height; }

bool RectangleCollider::IsColliding(Collider* collider)
{
	if (dynamic_cast<RectangleCollider*>(collider) != nullptr)
	{
		float aMinX = this->GetOrigin().x - this->GetWidth() / 2.f;
		float aMaxX = this->GetOrigin().x + this->GetWidth() / 2.f;
		float aMinY = this->GetOrigin().y - this->GetHeight() / 2.f;
		float aMaxY = this->GetOrigin().y + this->GetHeight() / 2.f;

		float bMinX = collider->GetOrigin().x - dynamic_cast<RectangleCollider*>(collider)->GetWidth() / 2.f;
		float bMaxX = collider->GetOrigin().x + dynamic_cast<RectangleCollider*>(collider)->GetWidth() / 2.f;
		float bMinY = collider->GetOrigin().y - dynamic_cast<RectangleCollider*>(collider)->GetHeight() / 2.f;
		float bMaxY = collider->GetOrigin().y + dynamic_cast<RectangleCollider*>(collider)->GetHeight() / 2.f;

		return (aMinX <= bMaxX && aMaxX >= bMinX) &&
			(aMinY <= bMaxY && aMaxY >= bMinY);
	}
	else if (dynamic_cast<CircleCollider*>(collider) != nullptr)
	{
		float nearestX = std::max(this->GetOrigin().x, std::min(collider->GetOrigin().x, this->GetOrigin().x + this->GetWidth()));
		float nearestY = std::max(this->GetOrigin().y, std::min(collider->GetOrigin().y, this->GetOrigin().y + this->GetHeight()));

		float deltaX = collider->GetOrigin().x - nearestX;
		float deltaY = collider->GetOrigin().y - nearestY;

		return (deltaX * deltaX + deltaY * deltaY) < dynamic_cast<CircleCollider*>(collider)->GetRadius() * dynamic_cast<CircleCollider*>(collider)->GetRadius();
	}
	return false;
}

bool ComputeContact(sf::Vector2f center, float radius, Collider* other, Contact& out)
{
	if (CircleCollider* circle = dynamic_cast<CircleCollider*>(other))
	{
		sf::Vector2f delta = center - circle->GetOrigin();
		float dist = delta.length();
		float penetration = radius + circle->GetRadius() - dist;
		if (penetration <= 0.f)
			return false;

		out.normal = dist > 0.0001f ? delta / dist : sf::Vector2f{ 0.f, -1.f };
		out.penetration = penetration;
		return true;
	}

	if (RectangleCollider* rect = dynamic_cast<RectangleCollider*>(other))
	{
		sf::Vector2f c = rect->GetOrigin();
		float halfW = rect->GetWidth() / 2.f;
		float halfH = rect->GetHeight() / 2.f;

		sf::Vector2f nearest{ std::clamp(center.x, c.x - halfW, c.x + halfW),
							  std::clamp(center.y, c.y - halfH, c.y + halfH) };
		sf::Vector2f delta = center - nearest;
		float dist = delta.length();

		if (dist > 0.0001f)
		{
			float penetration = radius - dist;
			if (penetration <= 0.f)
				return false;

			out.normal = delta / dist;
			out.penetration = penetration;
			return true;
		}

		float dx = center.x - c.x;
		float dy = center.y - c.y;
		float px = halfW - std::abs(dx);
		float py = halfH - std::abs(dy);

		if (px < py)
		{
			out.normal = { dx < 0.f ? -1.f : 1.f, 0.f };
			out.penetration = px + radius;
		}
		else
		{
			out.normal = { 0.f, dy < 0.f ? -1.f : 1.f };
			out.penetration = py + radius;
		}
		return true;
	}

	return false;
}
