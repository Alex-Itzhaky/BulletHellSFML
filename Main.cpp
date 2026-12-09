#include <SFML/Graphics.hpp>
#include <algorithm>
#include <iostream>
#include "Player.h"
#include "Enemy.h"
#include "BulletManager.h"
#include "EnemyManager.h"
#include "CollisionManager.h"

void HandleGame(BulletManager &bulletsEnemy, BulletManager &bulletsPlayer, Player &player, Enemy &enemy, float deltaTime, sf::RenderWindow &window);
void GameDraw(BulletManager &bulletsEnemy, BulletManager &bulletsPlayer, Player &player, Enemy &enemy, sf::RenderWindow &window);

int main()
{
    sf::RenderWindow window(sf::VideoMode({1280, 720}), "Game");
    window.setFramerateLimit(60);
    sf::Clock clock;

    BulletManager enemyBullets;
    BulletManager playerBullets;

    PlayerStats playerStats;
    Player player(playerBullets, playerStats);

    EnemyStats enemyStats;

    Enemy enemy(enemyBullets, enemyStats, {200.f, 200.f}, 30.f,
                {ShieldSide::Right, ShieldSide::Bottom}, player);
    Enemy enemy2(enemyBullets, enemyStats, {300.f, 250.f}, 30.f,
                 {ShieldSide::Right, ShieldSide::Bottom}, player);

    EnemyManager::GetInstance().SetBulletManager(enemyBullets);
    EnemyManager::GetInstance().SetTarget(player);
    EnemyManager::GetInstance()
        .CreateEnemy(EnemyPreset::Dummy, {250.f, 250.f});

    while (window.isOpen())
    {
        float deltaTime = clock.restart().asSeconds();

        while (const auto event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                window.close();
        }

        HandleGame(enemyBullets, playerBullets, player, enemy, deltaTime, window);
        GameDraw(enemyBullets, playerBullets, player, enemy, window);
    }
}

void HandleGame(BulletManager &bulletsEnemy, BulletManager &bulletsPlayer, Player &player, Enemy &enemy, float deltaTime, sf::RenderWindow &window)
{
    player.movePlayer(deltaTime);
    player.pointAtMouse(window);
    player.Update(deltaTime);
    player.HandleCollisions();

    enemy.Update(deltaTime);

    bulletsEnemy.Update(deltaTime);
    bulletsPlayer.Update(deltaTime);

    bulletsEnemy.DestroyDeadBullets();
    bulletsPlayer.DestroyDeadBullets();
}

void GameDraw(BulletManager &bulletsEnemy, BulletManager &bulletsPlayer, Player &player, Enemy &enemy, sf::RenderWindow &window)
{
    window.clear();
    {
        player.drawPlayer(player.shape, window);
        player.drawDebugCollider(window);
        enemy.Draw(window);
        bulletsEnemy.Draw(window);
        bulletsPlayer.Draw(window);
    }
    window.display();
}