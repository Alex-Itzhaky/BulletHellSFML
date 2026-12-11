#pragma once
#include "Bullet.h"
#include <list>
#include <SFML/Graphics.hpp>

class BulletManager
{
private:
	std::list<Bullet *> _bulletRegistry;

public:
	BulletManager() = default;
	~BulletManager();
	void AddBullet(Bullet *bullet);
	void DestroyDeadBullets();
	void Update(float dt, sf::RenderWindow &window);
	void Draw(sf::RenderWindow &window);
	void Reset();
};
