#include "Shoot.h"
#include "BulletManager.h"

Shoot::Shoot(BulletManager& manager, BulletType bulletType, float bulletInterval, float cooldown, int bulletsPerBurst, bool isPlayer) :
	_bulletType(bulletType),
	_bulletInterval(bulletInterval),
	_cooldown(cooldown),
	_bulletsPerBurst(bulletsPerBurst),
	_isFromPlayer(isPlayer),
	_bulletManager(manager)
{
}

bool Shoot::IsReady() const
{
	return !IsBursting() && _cooldownTimer <= 0.f && _intervalTimer <= 0.f;
}

bool Shoot::StartBurst()
{
	if (IsBursting() || _cooldownTimer > 0.f)
		return false;

	_bulletsLeft = _bulletsPerBurst;
	// _intervalTimer n'est plus remis à 0 : le délai du dernier tir reste valable
	return true;
}

bool Shoot::IsBursting() const
{
	return _bulletsLeft > 0;
}

bool Shoot::Update(float dt)
{
	if (_cooldownTimer > 0.f)
		_cooldownTimer -= dt;
	if (_intervalTimer > 0.f)
		_intervalTimer -= dt; // décompté en permanence, pas seulement pendant une salve

	if (!IsBursting() || _intervalTimer > 0.f)
		return false;

	--_bulletsLeft;
	_intervalTimer = _bulletInterval;

	if (_bulletsLeft == 0)
		_cooldownTimer = _cooldown;

	return true;
}

void Shoot::SetBulletType(BulletType type)
{
	_bulletType = type;
}

void Shoot::ShootBullet(sf::Vector2f pos, sf::Vector2f direction, float scale, float speed, sf::Color color, bool isPlayer)
{
	Bullet* bullet = nullptr;

	switch (_bulletType)
	{
	case BulletType::Ultraball:
		bullet = new UltraBullet(pos, direction, scale, speed, color);
		break;
	default:
		bullet = new Bullet(pos, direction, scale, speed, color, isPlayer);
		break;
	}

	_bulletManager.AddBullet(bullet); // le manager en devient propriétaire
}