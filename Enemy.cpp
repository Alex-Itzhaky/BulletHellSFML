#include "Enemy.h"
#include "Player.h"
#include "Bullet.h"
#include <algorithm>
#include "CollisionManager.h"
#include "EnemyManager.h"

Enemy::Enemy(BulletManager &bm, const EnemyStats &stats, sf::Vector2f pos, float size, const std::vector<ShieldSide> &shieldSides, Player &target)
	: _stats(stats), _enemyBulletStats(stats.bulletStats), _position(pos), _target(target),
	  _shoot(bm, BulletType::Regular, stats.FireRate, stats.ShotCooldown, stats.BulletsPerBurst, false),
	  _collider(pos, size * 1.14f, size * 1.14f),
	  _rotator(stats.TurnSpeed), _bulletManager(&bm), _player(&target)
{
	_shape.setPointCount(5);
	_shape.setPosition(_position);
	_shape.setFillColor(sf::Color::Red);
	_shape.setRadius(size);
	_shape.setOrigin(_shape.getGeometricCenter());

	SpawnShields(shieldSides, size);

	CollisionManager::GetInstance()
		.Register(this);
	for (Shield &shield : _shields)
	{
		CollisionManager::GetInstance().Register(&shield);
	}
}
Enemy::~Enemy()
{
	for (Shield &shield : _shields)
		CollisionManager::GetInstance().Unregister(&shield);
	CollisionManager::GetInstance().Unregister(this);
}
void Enemy::Update(float dt)
{
	if (!_isAlive)
		return;

	Die();
	if (!_isAlive)
		return;

	FaceTowards(_target.GetPosition(), dt);

	if (_shoot.Update(dt))
	{
		sf::Vector2f buletSpawnPos = _position + _facingDir * _shape.getRadius();
		_shoot.ShootBullet(buletSpawnPos, _facingDir, _enemyBulletStats, _enemyBulletStats.speedBase, false);
	}

	switch (_state)
	{
	case EnemyState::Reloading:
		UpdateReloading(dt);
		break;
	case EnemyState::Shooting:
		UpdateShooting();
		break;
	}
}

void Enemy::Draw(sf::RenderWindow &window)
{
	if (!_isAlive)
		return;

	for (Shield &shield : _shields)
	{
		shield.Draw(window);
		// shield.DrawDebugCollider(window);
	}

	window.draw(_shape);
	// DrawDebugCollider(window);
}

void Enemy::Die()
{
	if (!_isAlive)
		return;

	bool hit = false;

	for (Bullet *b : CollisionManager::GetInstance().GetCollisionsOfType<Bullet>(this))
	{
		if (!b->IsBulletFromPlayer() || !b->IsAlive())
			continue;

		hit = true;

		// SFX
		if (b->GetIsUltraBullet())
			AudioManager::get().play("enemyDieByUltra");
		else
			AudioManager::get().play("enemyDie");

		if (dynamic_cast<UltraBullet *>(b))
			continue;

		CircleCollider *bulletCollider = dynamic_cast<CircleCollider *>(b->GetCollider());
		Contact contact;
		if (bulletCollider && ComputeContact(bulletCollider->GetOrigin(), bulletCollider->GetRadius(), &_collider, contact))
			b->Bounce(contact.normal);
	}

	if (!hit)
		return;

	_isAlive = false;

	for (Shield &shield : _shields)
		shield.Break();

	for (Shield &shield : _shields)
		CollisionManager::GetInstance().Unregister(&shield);
	CollisionManager::GetInstance().Unregister(this);

	EnemyManager::GetInstance()
		.RemoveEnemyToList(this);
}

std::vector<Shield> &Enemy::GetShields()
{
	return _shields;
}

void Enemy::SetState(EnemyState state)
{
	_state = state;

	if (_state == EnemyState::Reloading)
		_reloadTimer = ReloadDuration;
}

void Enemy::UpdateReloading(float dt)
{
	_reloadTimer -= dt;
	if (_reloadTimer <= 0.f && _shoot.StartBurst())
		SetState(EnemyState::Shooting);
}

void Enemy::UpdateShooting()
{
	if (!_shoot.IsBursting())
		SetState(EnemyState::Reloading);
}

void Enemy::SpawnShields(const std::vector<ShieldSide> &sides, float size)
{
	if (sides.empty())
		return;

	for (ShieldSide side : {ShieldSide::Top, ShieldSide::Bottom, ShieldSide::Left, ShieldSide::Right})
	{
		if (std::find(sides.begin(), sides.end(), side) == sides.end())
			continue;

		_shields.push_back(Shield(side, _position, size, size * _stats.ShieldLengthFactor, _stats.ShieldThickness, _stats.ShieldGap, _stats.BouncyShields));
	}
}

void Enemy::FaceTowards(sf::Vector2f target, float dt)
{
	_rotator.LookAt(_position, target, dt);
	_facingDir = _rotator.GetFacingDirection();
	_shape.setRotation(sf::degrees(_rotator.GetAngle()));
}

Collider *Enemy::GetCollider() { return &_collider; }
BulletStats Enemy::GetBulletStats() { return _enemyBulletStats; };

void Enemy::SetShape(int shape)
{
	_shape.setPointCount(shape);
};

void Enemy::DrawDebugCollider(sf::RenderWindow &window)
{
	sf::Vector2f size{_collider.GetWidth(), _collider.GetHeight()};

	sf::RectangleShape debug(size);
	debug.setOrigin(size / 2.f);
	debug.setPosition(_collider.GetOrigin());
	debug.setFillColor(sf::Color::Transparent);
	debug.setOutlineColor(sf::Color::Green);
	debug.setOutlineThickness(2.f);
	window.draw(debug);
}

bool Enemy::IsAlive() const
{
	return _isAlive;
}
