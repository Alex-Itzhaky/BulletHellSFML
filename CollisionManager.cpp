#include "CollisionManager.h"
#include <algorithm>
#include <iostream>


void CollisionManager::Register(ICollidable* col)
{
	if (col == nullptr)
		return;

	if (std::find(_collidersRegistry.begin(), _collidersRegistry.end(), col) == _collidersRegistry.end())
	{
		_collidersRegistry.push_back(col);
	}
}

void CollisionManager::Unregister(ICollidable* col)
{
	_collidersRegistry.erase(std::remove(_collidersRegistry.begin(), _collidersRegistry.end(), col), _collidersRegistry.end());
}

bool CollisionManager::IsColliding(ICollidable* source)
{
	Collider* col = source->GetCollider();

	for (ICollidable* other : _collidersRegistry)
	{
		if (other == source) { continue; }

		if (col->IsColliding(other->GetCollider())) { return true; }
	}
	return false;
}

std::list<ICollidable*> CollisionManager::GetCollisions(ICollidable* source)
{
	std::list<ICollidable*> result;
	Collider* col = source->GetCollider();
	for (ICollidable* other : _collidersRegistry)
	{
		if (other == source) { continue; }

		if (col->IsColliding(other->GetCollider())) { result.push_back(other); }
	}
	return result;
}

CollisionManager& CollisionManager::GetInstance()
{
	static CollisionManager instance;
	return instance;
}



