#pragma once
#include <list>
#include "Collision.h"

class CollisionManager
{
private:
	std::list<ICollidable*> _collidersRegistry;
public:
	void Register(ICollidable* col);
	void Unregister(ICollidable* col);
	bool IsColliding(ICollidable* source);

	std::list<ICollidable*> GetCollisions(ICollidable* source);

	template<typename T>
	std::list<T*> GetCollisionsOfType(ICollidable* source)
	{
		std::list<T*> result;
		for (ICollidable* other : GetCollisions(source))
		{
			if (T* typed = dynamic_cast<T*>(other))
			{
				result.push_back(typed);
			}
		}
		return result;
	}

	template<typename T>
	std::list<T*> GetCollidablesOfAnyType()
	{
		std::list<T*> result;
		for (ICollidable* other : _collidersRegistry)
		{
			if (T* typed = dynamic_cast<T*>(other))
			{
				result.push_back(typed);
			}
		}
		return result;
	}

	static CollisionManager& GetInstance();
};

