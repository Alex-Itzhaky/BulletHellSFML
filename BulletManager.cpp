#include "BulletManager.h"
#include "CollisionManager.h"

BulletManager::~BulletManager()
{
	for (Bullet *b : _bulletRegistry)
		delete b;
}

void BulletManager::AddBullet(Bullet *bullet)
{
	_bulletRegistry.push_back(bullet);
}

void BulletManager::DestroyDeadBullets()
{
	std::list<Bullet *>::iterator it = _bulletRegistry.begin();
	while (it != _bulletRegistry.end())
	{
		if (!(*it)->IsAlive())
		{
			delete *it;
			CollisionManager::GetInstance().Unregister(*it);
			it = _bulletRegistry.erase(it);
		}
		else
		{
			it++;
		}
	}
}

void BulletManager::Update(float dt, sf::RenderWindow &window)
{
	DestroyDeadBullets();
	for (Bullet *b : _bulletRegistry)
	{
		b->update(dt, window);
	}
}

void BulletManager::Draw(sf::RenderWindow &window)
{
	for (Bullet *b : _bulletRegistry)
	{
		b->draw(window);
	}
}

void BulletManager::Reset()
{
	std::list<Bullet *>::iterator it = _bulletRegistry.begin();
	while (it != _bulletRegistry.end())
	{
		delete *it;
		CollisionManager::GetInstance().Unregister(*it);
		it = _bulletRegistry.erase(it);
	}
}
