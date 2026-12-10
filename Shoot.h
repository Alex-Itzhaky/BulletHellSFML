#pragma once
#include "Bullet.h"
#include "BulletType.h"
#include "AudioManager.hpp"

class BulletManager;

class Shoot
{
public:
	Shoot(BulletManager &manager, BulletType bulletType, float bulletInterval, float cooldown, int bulletsPerBurst, bool isPlayer = false);

	bool Update(float dt);
	bool StartBurst();
	bool IsBursting() const;
	void ShootBullet(sf::Vector2f pos, sf::Vector2f direction, const BulletStats &bulletStats, float speed, sf::Color color, bool isPlayer);

	bool IsReady() const;
	void SetBulletType(BulletType type);

private:
	BulletManager &_bulletManager;
	BulletType _bulletType;
	float _bulletInterval;
	float _cooldown;
	int _bulletsPerBurst;
	bool _isFromPlayer;

	int _bulletsLeft = 0;
	float _intervalTimer = 0.f;
	float _cooldownTimer = 0.f;
};
