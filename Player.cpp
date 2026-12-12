#include <algorithm>
#include <cmath>
#include <iostream>
#include <list>
#include "Player.h"
#include "CollisionManager.h"
#include "Bullet.h"
#include "Enemy.h"
#include "Shield.h"
#include "GameLoop.h"

Player::Player(BulletManager &bullets, const PlayerStats &stats)
	: _collider(scale * 0.48f, position),
	  _stats(stats),
	  _shoot(bullets, BulletType::Regular, stats.FireInterval, 0.f, 1, true)
{
	shape.setPointCount(3);

	shape.setPoint(0, sf::Vector2f(-scale * 0.5f, scale * 0.8f));
	shape.setPoint(1, sf::Vector2f(scale, 0.f));
	shape.setPoint(2, sf::Vector2f(-scale * 0.5f, -scale * 0.8f));

	shape.setOrigin(shape.getGeometricCenter());
	shape.setFillColor(sf::Color::Cyan);

	position = sf::Vector2f(300, 400);
	velocity = {0, 0};
	shape.setPosition(position);
	_collider.SetOrigin(position);

	CollisionManager::GetInstance().Register(this);
}

Player::~Player()
{
	CollisionManager::GetInstance().Unregister(this);
}

sf::Vector2f Player::GetPosition()
{
	return position;
}

Collider *Player::GetCollider()
{
	return &_collider;
}

bool Player::IsAlive() const
{
	return _isAlive;
}

void Player::Kill()
{
	if (!_isAlive)
		return;

	// DIE FLASH
	ScreenFlash::Init();
	ScreenFlash::FlashStart(0.5f, sf::Color(140, 0, 0));

	_isAlive = false;
	velocity = {0.f, 0.f};
	AudioManager::get().play("playerDie");
	CollisionManager::GetInstance().Unregister(this);
	std::cout << "Le joueur est mort" << '\n';

	GameLoop::GetInstance().GameOver();
}

void Player::ResetPlayer()
{
	_isAlive = true;
	_hasUltraBall = false;
	shape.setFillColor(sf::Color::Cyan);
	CollisionManager::GetInstance().Register(this);
}

void Player::movePlayer(float deltaTime)
{
	if (!_isAlive)
		return;

	sf::Vector2f direction;

	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Z))
		direction.y--;
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S))
		direction.y++;
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D))
		direction.x++;
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Q))
		direction.x--;

	if (direction.length() > 0)
	{
		direction = direction.normalized();

		velocity += direction * acceleration * deltaTime;
		velocity = std::min(speedCurrent, velocity.length()) * velocity.normalized();
	}
	else if (velocity.length() > 0)
	{
		velocity = std::max(0.f, velocity.length() - (acceleration * deltaTime)) * velocity.normalized();
	}

	position += velocity * deltaTime;
	_collider.SetOrigin(position);

	ResolveShields();
	ClampToScreen();

	shape.setPosition(position);
	_collider.SetOrigin(position);
}

void Player::ResolveShields()
{
	for (Shield *shield : CollisionManager::GetInstance().GetCollisionsOfType<Shield>(this))
	{
		if (shield->IsBroken())
			continue;

		Contact contact;
		if (!ComputeContact(position, _collider.GetRadius(), shield->GetCollider(), contact))
			continue;

		position += contact.normal * contact.penetration;
		_collider.SetOrigin(position);

		float into = velocity.dot(contact.normal);
		if (into < 0.f)
			velocity -= contact.normal * into;
	}
}

void Player::ClampToScreen()
{
	const float margin = scale;

	float x = std::clamp(position.x, margin, _stats.ScreenWidth - margin);
	float y = std::clamp(position.y, margin, _stats.ScreenHeight - margin);

	if (x != position.x)
		velocity.x = 0.f;
	if (y != position.y)
		velocity.y = 0.f;

	position = {x, y};
}

void Player::pointAtMouse(sf::RenderWindow &window)
{
	if (!_isAlive)
		return;

	sf::Vector2f mousePos = static_cast<sf::Vector2f>(sf::Mouse::getPosition(window));
	sf::Vector2f toMouse = mousePos - position;
	if (toMouse.length() < 0.0001f)
		return;

	_facingDir = toMouse.normalized();
	shape.setRotation(sf::radians(std::atan2(_facingDir.y, _facingDir.x)));
}

void Player::Update(float dt)
{
	ScreenFlash::Update(dt);

	if (!_isAlive)
		return;

	if (_hasUltraBall)
	{
		shape.setFillColor(sf::Color::Yellow);
		speedCurrent = speedSuper;
	}
	else
	{
		shape.setFillColor(_stats.BulletColor);
		speedCurrent = speedBase;
	}

	if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Left) && _shoot.IsReady())
		_shoot.StartBurst();

	if (_shoot.Update(dt))
	{
		sf::Vector2f spawnPos = position + _facingDir * (scale + _playerBullet.scale);

		_shoot.SetBulletType(_hasUltraBall ? BulletType::Ultraball : BulletType::Regular);
		float bulletSpeed = _hasUltraBall
								? _playerBullet.speedBase * _stats.UltraBallBaseSpeedMultiplier
								: _playerBullet.speedBase;
		_hasUltraBall = false;
		_shoot.ShootBullet(spawnPos, _facingDir, _playerBullet, bulletSpeed, true);
	}
}

void Player::HandleCollisions()
{
	if (!_isAlive)
		return;

	CollisionManager &collisions = CollisionManager::GetInstance();

	// Toucher un ennemi tue le joueur
	if (!collisions.GetCollisionsOfType<Enemy>(this).empty())
	{
		// Kill();
		return;
	}

	for (Bullet *b : collisions.GetCollisionsOfType<Bullet>(this))
	{
		if (!b->IsBulletFromPlayer())
		{
			Kill();
			return;
		}

		if (dynamic_cast<UltraBullet *>(b))
			continue;

		if ((*b).GetBounceCount() >= 2)
		{
			b->KillBullet();
			_hasUltraBall = true;
		}
	}
}

void Player::drawPlayer(sf::ConvexShape shape, sf::RenderWindow &window)
{
	ScreenFlash::Draw(window);

	if (!_isAlive)
		return;

	window.draw(shape);
}

void Player::drawDebugCollider(sf::RenderWindow &window)
{
	float r = _collider.GetRadius();
	sf::CircleShape debug(r);
	debug.setOrigin({r, r});
	debug.setPosition(_collider.GetOrigin());
	debug.setFillColor(sf::Color::Transparent);
	debug.setOutlineColor(sf::Color::Green);
	debug.setOutlineThickness(1.f);
	window.draw(debug);
}