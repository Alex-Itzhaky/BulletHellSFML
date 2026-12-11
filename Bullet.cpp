#include "Bullet.h"
#include "CollisionManager.h"
#include "Shield.h"
#include "Enemy.h"
#include "Player.h"
#include <algorithm>
#include <cmath>
#include "FeedbackShakeValue.h"
#include "ScreenFlash.h"

namespace
{
	constexpr float ScreenWidth = 1280.f;
	constexpr float ScreenHeight = 720.f;

	sf::Vector2f Reflect(sf::Vector2f dir, sf::Vector2f normal)
	{
		return dir - 2.f * dir.dot(normal) * normal;
	}

	bool ShouldBounceOn(ICollidable *other)
	{
		return dynamic_cast<Bullet *>(other) == nullptr && dynamic_cast<Player *>(other) == nullptr && dynamic_cast<Enemy *>(other) == nullptr;
	}

}

Bullet::Bullet(sf::Vector2f pos, sf::Vector2f direction, const BulletStats &bulletStats, float speed, sf::Color color, bool isPlayer)
	: speedCurrent(speed), _thisBullet(bulletStats), shape(bulletStats.scale), color(color),
	  _facingDir(direction), _position(pos), isAlive(true),
	  isFromPlayer(isPlayer), _col(bulletStats.scale, pos)
{
	_thisBullet.speedBase = speed;
	shape.setRadius(bulletStats.scale);
	shape.setOrigin(shape.getGeometricCenter());
	shape.setFillColor(color);
	shape.setPosition(_position);

	CollisionManager::GetInstance().Register(this);
}

Bullet::~Bullet()
{
	CollisionManager::GetInstance().Unregister(this);
}

Collider *Bullet::GetCollider() { return &_col; }

int Bullet::GetBounceCount()
{
	return _thisBullet.bounceCount;
};

bool Bullet::GetIsUltraBullet()
{
	return dynamic_cast<UltraBullet *>(this);
};

void Bullet::Bounce(sf::Vector2f normal)
{
	if (_thisBullet.bounceCount >= _thisBullet.bounceMax)
	{
		isAlive = false;
		return;
	}

	if (isFromPlayer && GetIsUltraBullet())
		AudioManager::get().play("ultraBulletBounce");

	_facingDir = Reflect(_facingDir, normal);
	_thisBullet.bounceCount++;
	speedCurrent = _thisBullet.speedBase * (1 + (_thisBullet.speedMultiplier * _thisBullet.bounceCount));
	if (_thisBullet.bounceCount == (_thisBullet.bounceMax - 0))
	{
		shape.setFillColor(sf::Color(200, 0, 0, 230));
	}
}

void Bullet::MoveWindow(sf::RenderWindow &window, sf::Vector2i newPos)
{
	sf::Vector2i pos = window.getPosition();
	pos += newPos;
	window.setPosition(pos);
};

bool Bullet::IsBulletFromPlayer()
{
	return isFromPlayer;
}

void Bullet::SetPosition(sf::Vector2f pos)
{
	_position = pos;
	shape.setPosition(pos);
	_col.SetOrigin(pos);
}

bool Bullet::IsAlive() const
{
	return isAlive;
}

void Bullet::KillBullet()
{
	isAlive = false;
}

void Bullet::HandleCollisions()
{
	const bool isUltra = dynamic_cast<UltraBullet *>(this) != nullptr;

	// Change color for Ultra
	if (isFromPlayer && _thisBullet.bounceCount >= 2)
	{
		shape.setFillColor(sf::Color::Yellow);
	}
	for (ICollidable *other : CollisionManager::GetInstance().GetCollisions(this))
	{
		if (!isAlive)
			return;

		if (Shield *shield = dynamic_cast<Shield *>(other))
		{
			if (!isFromPlayer || shield->IsBroken())
				continue;

			if (isUltra)
			{
				shield->Break();
				continue;
			}

			if (!shield->IsBouncy())
			{
				KillBullet();
				return;
			}
		}
		else if (Enemy *enemy = dynamic_cast<Enemy *>(other))
		{
			if (isFromPlayer && enemy->IsAlive())
				enemy->Die();
			continue;
		}
		else if (Bullet* bullet = dynamic_cast<Bullet*>(other))
		{
			if (!bullet->IsBulletFromPlayer() && isUltra)
			{
				bullet->isAlive = false;
			}
			continue;
		}
		else if (isUltra || !ShouldBounceOn(other))
		{
			continue;
		}

		Contact contact;
		if (!ComputeContact(_position, shape.getRadius(), other->GetCollider(), contact))
			continue;

		if (_facingDir.dot(contact.normal) >= 0.f)
			continue;

		_position += contact.normal * contact.penetration;
		Bounce(contact.normal);
		SetPosition(_position);
	}
}

void Bullet::update(float dt, sf::RenderWindow &window)
{
	if (!isAlive)
		return;

	if (isAlive)
		HandleCollisions();

	_position += speedCurrent * _facingDir * dt;

	float r = shape.getRadius();
	float totalDist = speedCurrent * dt;
	float stepSize = std::max(1.f, r * 0.5f);
	int steps = std::max(1, static_cast<int>(std::ceil(totalDist / stepSize)));
	float subDt = dt / static_cast<float>(steps);

	for (int i = 0; i < steps && isAlive; ++i)
	{
		_position += speedCurrent * _facingDir * subDt;
		int shakeStrength = std::clamp(10 * (1 + (1 * _thisBullet.bounceCount)), 0, 20);
		//              BaseSpeed         per Bounce       BounceCount
		// Bords de l'écran
		if (_position.x - r < 0.f)
		{
			_position.x = r;
			Bounce({1.f, 0.f});

			if (GetIsUltraBullet())
				MoveWindow(window, {-shakeStrength, 0});
		} // LEFT
		else if (_position.x + r > ScreenWidth)
		{
			_position.x = ScreenWidth - r;
			Bounce({-1.f, 0.f});

			if (GetIsUltraBullet())
				MoveWindow(window, {shakeStrength, 0});
		} // RIGHT

		if (_position.y - r < 0.f)
		{
			_position.y = r;
			Bounce({0.f, 1.f});

			if (GetIsUltraBullet())
				MoveWindow(window, {0, -shakeStrength});
		} // UP
		else if (_position.y + r > ScreenHeight)
		{
			_position.y = ScreenHeight - r;
			Bounce({0.f, -1.f});

			if (GetIsUltraBullet())
				MoveWindow(window, {0, shakeStrength});
		} // DOWN

		SetPosition(_position);

		if (isAlive)
			HandleCollisions();
	}
}

void Bullet::draw(sf::RenderWindow &window)
{
	window.draw(shape);
}

UltraBullet::UltraBullet(sf::Vector2f pos, sf::Vector2f direction, const BulletStats &bulletStats, float speed, sf::Color color)
	: Bullet(pos, direction, {}, speed, color, true),
	  trail(50, shape, sf::Color::Yellow)
{
	_thisBullet.bounceMax = 10;
	_thisBullet.scale *= 0.9f;
	_thisBullet.speedMultiplier = .5f;
	trail.Init();

	ScreenFlash::Init();
	ScreenFlash::FlashStart(.3f, sf::Color(221, 222, 127));
}

void UltraBullet::update(float dt, sf::RenderWindow &window)
{
	Bullet::update(dt, window);
	trail.Update(dt);
	ScreenFlash::Update(dt);
	FeedbackShakeValue::GetInstance().Update(dt);
}

void UltraBullet::draw(sf::RenderWindow &window)
{
	Bullet::draw(window);
	trail.Draw(window);
	ScreenFlash::Draw(window);
}

void UltraBullet::KillBullet()
{
	Bullet::KillBullet();
	trail.Stop();
}
