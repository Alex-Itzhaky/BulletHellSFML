#pragma once
#include <vector>
#include "Entity.h"
#include "Shield.h"

enum class EnemyState
{
	Reloading,
	Shooting,
};

class Enemy : public Entity, ICollidable
{
	
public:
	Enemy(sf::Vector2f pos, float size, const std::vector<ShieldSide>& shieldSides, const Entity& target);

	void Update(float dt) override;
	void Draw(sf::RenderWindow& window) override;

	void OnHitBy(Entity* shooter);
	std::vector<Shield>& GetShields();
	Collider* GetCollider() override;

private:
	using Entity::SetPosition; //Empeche l'ennemi d'être bougé en dehors du constructeur, peut être retiré si on veut des ennemis qui bougent dans le futur

	void SetState(EnemyState state);
	void UpdateReloading(float dt);
	void UpdateShooting();
	void SpawnShields(const std::vector<ShieldSide>& sides, float size);

	float ReloadDuration = 2.f;

	EnemyState _state = EnemyState::Reloading;
	float _reloadTimer = ReloadDuration;
	const Entity& _target;
	std::vector<Shield> _shields;
};