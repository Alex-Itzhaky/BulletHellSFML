#pragma once
#include <SFML/Graphics.hpp>
#include <iostream>
#include "Collision.h"
#include "TrailRenderer.h"

class Bullet : public ICollidable
{
public:
	virtual ~Bullet();
	Bullet(sf::Vector2f pos, sf::Vector2f direction, float scale, float speed, sf::Color color = sf::Color::White, bool isPlayer = false);
	virtual void update(float dt);
	virtual void draw(sf::RenderWindow& window);
	//void SetOwner(Entity *NewOwner);
	void Bounce(sf::Vector2f normal);
	bool IsBulletFromPlayer();
	void SetPosition(sf::Vector2f pos);
	bool IsAlive() const;
	virtual void KillBullet();
	Collider* GetCollider() override;
	void HandleCollisions();
	// sf::Vector2f getPosition() const { return shape.getPosition(); }

protected:
	bool isFromPlayer = false;
	float speedBase;
	float speedCurrent;
	float speedMultiplier;
	float scale;
	int damage;
	int bounceMax;
	int bounceCount;
	bool isAlive;
	sf::Color color = sf::Color::White;
	sf::Vector2f _position;
	sf::Vector2f _facingDir;

	CircleCollider _col{scale, _position};
	sf::CircleShape shape;
};

class UltraBullet : public Bullet 
{
public:
	UltraBullet(sf::Vector2f pos, sf::Vector2f direction, float scale, float speed, sf::Color color);

	void update(float dt) override;
	void draw(sf::RenderWindow& window) override;
	void KillBullet() override;
private:
	TrailRenderer trail;
};