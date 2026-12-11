#pragma once
#include <SFML/Graphics.hpp>
#include <iostream>
#include "Collision.h"
#include "TrailRenderer.h"
#include "AudioManager.hpp"

struct BulletStats
{
	float speedBase = 300.f;
	float speedMultiplier = 0.2f;
	float scale = 10.0f;
	int damage = 1;
	int bounceMax = 3;
	int bounceCount = 0;
};

class Bullet : public ICollidable
{
public:
	virtual ~Bullet();
	Bullet(sf::Vector2f pos, sf::Vector2f direction, const BulletStats &bulletStats, float speed, sf::Color color, bool isPlayer = false);
	virtual void update(float dt, sf::RenderWindow &window);
	virtual void draw(sf::RenderWindow &window);
	// void SetOwner(Entity *NewOwner);
	void Bounce(sf::Vector2f normal);
	void MoveWindow(sf::RenderWindow &window, sf::Vector2i newPos);
	bool IsBulletFromPlayer();
	void SetPosition(sf::Vector2f pos);
	bool IsAlive() const;
	virtual void KillBullet();
	Collider *GetCollider() override;
	int GetBounceCount();
	bool GetIsUltraBullet();
	void HandleCollisions();
	// sf::Vector2f getPosition() const { return shape.getPosition(); }

protected:
	bool isFromPlayer = false;
	float speedCurrent;
	BulletStats _thisBullet;
	bool isAlive;
	sf::Color color = sf::Color::White;
	sf::Vector2f _position;
	sf::Vector2f _facingDir;

	CircleCollider _col{_thisBullet.scale, _position};
	sf::CircleShape shape;
};

class UltraBullet : public Bullet
{
public:
	UltraBullet(sf::Vector2f pos, sf::Vector2f direction, const BulletStats &bulletStats, float speed, sf::Color color);

	void update(float dt, sf::RenderWindow &window) override;
	void draw(sf::RenderWindow &window) override;
	void KillBullet() override;

private:
	TrailRenderer trail;
};