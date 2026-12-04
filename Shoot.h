#pragma once
#include "bullet.h"
#include "BulletType.h"

class Entity; // forward declaration, pas d'include de Entity.h

class Shoot
{
public:
	Shoot(BulletType bulletType, float bulletInterval, float cooldown, int bulletsPerBurst, Entity* owner);

	void Update(float dt);
	bool StartBurst();
	bool IsBursting() const;

private:
	void ShootBullet();

	BulletType _bulletType;
	float _bulletInterval;
	float _cooldown;      
	int _bulletsPerBurst;
	Entity* _owner;

	int _bulletsLeft = 0;
	float _intervalTimer = 0.f;
	float _cooldownTimer = 0.f;
};

