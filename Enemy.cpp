#include "Enemy.h"
#include "Player.h"
#include <algorithm>
#include "CollisionManager.h"

//Placeholder
class Player;


namespace
{
	constexpr float TurnSpeed = 90.f;          
	constexpr float FireRate = 0.15f;          
	constexpr float ShotCooldown = 2.f;        
	constexpr int   BulletsPerBurst = 3;

	constexpr float ShieldLengthFactor = 3.f;  
	constexpr float ShieldThickness = 8.f;
	constexpr float ShieldGap = 10.f;
}

Enemy::Enemy(BulletManager& manager, const EnemyStats& stats, sf::Vector2f pos, float size, const std::vector<ShieldSide>& shieldSides, Player& target) : _stats(stats), _position(pos), _target(target),
_shoot(manager, BulletType::Regular, stats.FireRate, stats.ShotCooldown, stats.BulletsPerBurst, false),
_collider(pos, size * 1.14f, size * 1.14f),
_rotator(stats.TurnSpeed)
{
	_shape.setPointCount(5);
	_shape.setPosition(_position);
	_shape.setFillColor(sf::Color::Red);
	_shape.setRadius(size);
	_shape.setOrigin(_shape.getGeometricCenter());

	SpawnShields(shieldSides, size);

	CollisionManager::GetInstance().Register(this);
	for (Shield& shield : _shields)
	{
		CollisionManager::GetInstance().Register(this);
	}
}
void Enemy::Update(float dt)
{
	FaceTowards(_target.GetPosition(), dt);
	
	if (_shoot.Update(dt))
	{
		sf::Vector2f buletSpawnPos = _position + _facingDir * _shape.getRadius();
		_shoot.ShootBullet(buletSpawnPos, _facingDir, _stats.BulletScale, _stats.BulletSpeed, sf::Color::Red, false);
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

void Enemy::Draw(sf::RenderWindow& window)
{
	for (Shield& shield : _shields)
	{
		shield.Draw(window);
		shield.DrawDebugCollider(window);
	}

	window.draw(_shape);
	DrawDebugCollider(window);
}

void Enemy::Die()
{
	std::list<Bullet*> collisions = CollisionManager::GetInstance().GetCollisionsOfType<Bullet>(this);
	
	if (collisions.empty())
		return;
	
	for (Bullet* b : collisions)
	{
		if (b->IsBulletFromPlayer())
		{
			//Faire rebondir la balle
			//Tuer ennemi
		}
	}
}

std::vector<Shield>& Enemy::GetShields()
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

void Enemy::SpawnShields(const std::vector<ShieldSide>& sides, float size)
{
	if (sides.empty())
		return;

	for (ShieldSide side : { ShieldSide::Top, ShieldSide::Bottom, ShieldSide::Left, ShieldSide::Right })
	{
		if (std::find(sides.begin(), sides.end(), side) == sides.end())
			continue;


		_shields.push_back(Shield(side, _position, size, size * _stats.ShieldLengthFactor, _stats.ShieldThickness, _stats.ShieldGap));
	}
}

void Enemy::FaceTowards(sf::Vector2f target, float dt)
{
	_rotator.LookAt(_position, target, dt);
	_facingDir = _rotator.GetFacingDirection();
	_shape.setRotation(sf::degrees(_rotator.GetAngle()));
}

Collider* Enemy::GetCollider() { return &_collider; }

void Enemy::DrawDebugCollider(sf::RenderWindow& window)
{
	sf::Vector2f size{ _collider.GetWidth(), _collider.GetHeight() };

	sf::RectangleShape debug(size);
	debug.setOrigin(size / 2.f);
	debug.setPosition(_collider.GetOrigin());
	debug.setFillColor(sf::Color::Transparent);
	debug.setOutlineColor(sf::Color::Green);
	debug.setOutlineThickness(2.f);
	window.draw(debug);
}