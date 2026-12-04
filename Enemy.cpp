#include "Enemy.h"
#include <algorithm>

//Placeholder
class Player : public Entity {};

namespace
{
	constexpr float TurnSpeed = 90.f;          
	constexpr float FireRate = 0.15f;          
	constexpr float ShotCooldown = 0.f;        
	constexpr int   BulletsPerBurst = 3;

	constexpr float ShieldLengthFactor = 3.f;  
	constexpr float ShieldThickness = 8.f;
	constexpr float ShieldGap = 10.f;
}

Enemy::Enemy(sf::Vector2f pos, float size, const std::vector<ShieldSide>& shieldSides, const Entity& target) :
	Entity(pos, target.GetPosition() - pos, size, sf::Color::Red,
		BulletType::Regular, FireRate, ShotCooldown, BulletsPerBurst, TurnSpeed),
	_target(target)
{
	SpawnShields(shieldSides, size);
}

void Enemy::Update(float dt)
{
	FaceTowards(_target.GetPosition(), dt);
	_shoot.Update(dt);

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
		shield.Draw(window);

	Entity::Draw(window);
}

void Enemy::OnHitBy(Entity* shooter)
{
	if (dynamic_cast<Player*>(shooter))
		Kill();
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

		_shields.push_back(Shield(side, GetPosition(), size, size * ShieldLengthFactor, ShieldThickness, ShieldGap));
	}
}

Collider* Enemy::GetCollider() { return &_collider; }