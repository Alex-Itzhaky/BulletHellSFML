#pragma once
#include <SFML/Graphics.hpp>
#include "Collision.h"
#include "Shoot.h"
#include "ScreenFlash.h"

class BulletManager;

struct PlayerStats
{
	float ScreenWidth = 1280.f;
	float ScreenHeight = 720.f;

	float FireInterval = 1.f;
	float UltraBallBaseSpeedMultiplier = 4.f;
	sf::Color BulletColor = sf::Color::Cyan;
};

class Player : public ICollidable
{
public:
	Player(BulletManager &bullets, const PlayerStats &stats = PlayerStats());
	~Player();
	Player(const Player &) = delete;
	Player &operator=(const Player &) = delete;

	sf::ConvexShape shape;
	sf::Vector2f position;
	sf::Vector2f velocity;

	float speedCurrent = 300.f;
	const float speedBase = 300.f;
	const float speedSuper = speedBase * 1.5;
	float acceleration = 3600.f;
	float scale = 30.f;
	CircleCollider _collider;

	sf::Vector2f GetPosition();
	Collider *GetCollider() override;

	bool IsAlive() const;
	void Kill();
	void ResetPlayer();
	void movePlayer(float deltaTime);
	void pointAtMouse(sf::RenderWindow &window);
	void Update(float dt);
	void HandleCollisions();
	void drawPlayer(sf::ConvexShape shape, sf::RenderWindow &window);

	void drawDebugCollider(sf::RenderWindow &window);

private:
	void ResolveShields();
	void ClampToScreen();

	PlayerStats _stats;
	BulletStats _playerBullet;
	Shoot _shoot;
	sf::Vector2f _facingDir{1.f, 0.f};
	bool _hasUltraBall = false;
	bool _isAlive = true;
};