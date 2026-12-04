#include "Entity.h"

Entity::Entity(sf::Vector2f startPosition, sf::Vector2f startDirection, float size, sf::Color color,
               BulletType toShoot, float firerate, float cooldown, int bulletsPerBurst, float turnSpeed) : _collider(size, startPosition),
                                                                                                           _rotator(turnSpeed, startDirection),
                                                                                                           _shoot(toShoot, firerate, cooldown, bulletsPerBurst, this)
{
    _shape.setRadius(size);
    _shape.setFillColor(color);
    _shape.setOrigin(sf::Vector2f{size, size});
    _shape.setPosition(startPosition);
}

Collider *Entity::GetCollider() { return &_collider; }

sf::Vector2f Entity::GetDirection() const { return _rotator.GetFacingDirection(); }

sf::Vector2f Entity::GetPosition() const { return _shape.getPosition(); }

float Entity::GetSize() const { return _shape.getRadius(); }

void Entity::SetPosition(sf::Vector2f pos)
{
    _shape.setPosition(pos);
    _collider.SetOrigin(pos);
}

void Entity::Kill() { _isAlive = false; }

bool Entity::IsAlive() { return _isAlive; }

void Entity::Draw(sf::RenderWindow &window) { window.draw(_shape); }

void Entity::FaceTowards(sf::Vector2f target, float dt)
{
    _rotator.LookAt(GetPosition(), target, dt);
}