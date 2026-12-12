#pragma once
#include <vector>
#include "Shield.h"
#include "Shoot.h"
#include "Rotator.h"
#include "Collision.h"

class Player;
class BulletManager;

enum class EnemyState
{
	Reloading,
	Shooting,
};

struct EnemyStats
{
	float TurnSpeed = 90.f;
	float FireRate = 0.15f;
	float ShotCooldown = 0.f;
	int BulletsPerBurst = 3;

	float ShieldLengthFactor = 3.f;
	float ShieldThickness = 8.f;
	float ShieldGap = 10.f;
	bool BouncyShields = true;

	BulletStats bulletStats;
};

class Enemy : public ICollidable
{

public:
	Enemy(BulletManager &manager, const EnemyStats &stats, sf::Vector2f pos, float size, const std::vector<ShieldSide> &shieldSides, Player &target);
	Enemy(const Enemy &) = delete;
	Enemy &operator=(const Enemy &) = delete;
	~Enemy();

	void Update(float dt);
	void Draw(sf::RenderWindow &window);

	void Die();
	std::vector<Shield> &GetShields();
	Collider *GetCollider() override;
	BulletStats GetBulletStats();

	void SetShape(int shape);

	void FaceTowards(sf::Vector2f target, float dt);

	void DrawDebugCollider(sf::RenderWindow &window);
	bool IsAlive() const;

private:
	bool _isAlive = true;

	void SetState(EnemyState state);
	void UpdateReloading(float dt);
	void UpdateShooting();
	void SpawnShields(const std::vector<ShieldSide> &sides, float size);

	float ReloadDuration = 2.f;

	EnemyState _state = EnemyState::Reloading;
	float _reloadTimer = ReloadDuration;
	Player &_target;
	std::vector<Shield> _shields;
	sf::Vector2f _position;
	sf::Vector2f _facingDir;

	Shoot _shoot;
	Rotator _rotator;
	RectangleCollider _collider;
	sf::CircleShape _shape;
	EnemyStats _stats;
	BulletStats _enemyBulletStats;

	BulletManager *_bulletManager = nullptr;
	Player *_player = nullptr;
};