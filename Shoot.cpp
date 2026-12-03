#include "Shoot.h"
#include "Entity.h"

Shoot::Shoot(BulletType bulletType, float bulletInterval, float cooldown, int bulletsPerBurst, Entity* owner) :
	_bulletType(bulletType),
	_bulletInterval(bulletInterval),
	_cooldown(cooldown),
	_bulletsPerBurst(bulletsPerBurst),
	_owner(owner)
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

void Shoot::Update(float dt)
{
	if (_cooldownTimer > 0.f)
		_cooldownTimer -= dt;

	if (!IsBursting())
		return;

	_intervalTimer -= dt;
	if (_intervalTimer > 0.f)
		return;

	ShootBullet();
	--_bulletsLeft;
	_intervalTimer = _bulletInterval;

	if (_bulletsLeft == 0)
		_cooldownTimer = _cooldown;
}

void Shoot::ShootBullet()
{
	sf::Vector2f dir = _owner->GetDirection();
	sf::Vector2f pos = _owner->GetPosition() + dir * _owner->GetSize();

	//Quand le bulletManager fonctionnera
	//BulletManager::Spawn(_bulletType, pos, dir, _owner);
}