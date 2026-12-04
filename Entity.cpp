#include "Entity.h"

Entity::Entity(sf::Vector2f pos) : _collider(20.f, pos)
{
    _position = pos;
    shape.setOrigin(shape.getGeometricCenter());
    shape.setPosition(pos);
    shape.setFillColor(sf::Color::Cyan);
}

Collider *Entity::GetCollider()
{
    return &_collider;
}

void Entity::Kill()
{
}

sf::Vector2f Entity::GetPosition()
{
    return _position;
}

sf::Vector2f Entity::GetFacingDir()
{
    return {1.f, 0.f};
}