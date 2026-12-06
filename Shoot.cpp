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

bool Shoot::StartBurst()
{
	if (IsBursting() || _cooldownTimer > 0.f)
		return false;

	_bulletsLeft = _bulletsPerBurst;
	_intervalTimer = 0.f;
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

	if (!IsBursting())
		return false;

	_intervalTimer -= dt;
	if (_intervalTimer > 0.f)
		return false;

	--_bulletsLeft;
	_intervalTimer = _bulletInterval;

	if (_bulletsLeft == 0)
		_cooldownTimer = _cooldown;

	return true;
}

void Shoot::ShootBullet(sf::Vector2f pos, sf::Vector2f direction, float scale, float speed, sf::Color color, bool isPlayer)
{
	Bullet* bullet = new Bullet(direction, scale, speed, color, isPlayer);
	bullet->SetPosition(pos);

	_bulletManager.AddBullet(bullet);
	//Quand le bulletManager fonctionnera
	//BulletManager::Spawn(_bulletType, pos, dir, _owner);
}