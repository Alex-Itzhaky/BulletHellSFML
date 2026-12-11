#include <SFML/Graphics.hpp>
#include <algorithm>
#include <iostream>
#include "Player.h"
#include "Enemy.h"
#include "BulletManager.h"
#include "EnemyManager.h"
#include "CollisionManager.h"
#include "WaveManager.h"
#include "GameLoop.h"
#include "TimeManager.h"
#include "ScreenFlash.h"

#include <SFML/Audio.hpp>
#include <filesystem>
#include <vector>
#include <cstdint>
#include <cmath>
#include "AudioManager.hpp"

void HandleGame(BulletManager &bulletsEnemy, BulletManager &bulletsPlayer, Player &player, float deltaTime, sf::RenderWindow &window);
void GameDraw(BulletManager &bulletsEnemy, BulletManager &bulletsPlayer, Player &player, sf::RenderWindow &window);
int main()
{
    AudioManager::get().loadAllFromFolder("SFX");
    std::srand(static_cast<unsigned int>(std::time(nullptr))); // Random
    sf::RenderWindow window(sf::VideoMode({1280, 720}), "UltraBall");
    window.setFramerateLimit(60);
    sf::Clock clock;
    srand(time(nullptr));

    BulletManager enemyBullets;
    BulletManager playerBullets;

    PlayerStats playerStats;
    Player player(playerBullets, playerStats);

    EnemyManager::GetInstance().SetBulletManager(enemyBullets);
    EnemyManager::GetInstance().SetTarget(player);

    //EnemyManager::GetInstance()
    //    .CreateEnemy(EnemyPreset::TylerOneMachineGun23, {250.f, 250.f});

    GameLoop::GetInstance().Intro(window);
    AudioManager::get().playMusic("Music/theme.ogg");
    while (window.isOpen())
    {
        float deltaTime = clock.restart().asSeconds() * TimeManager::GetInstance().timeScale;

        while (const auto event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                window.close();
            if (event->is<sf::Event::KeyPressed>() && sf::Keyboard::isKeyPressed(sf::Keyboard::Scancode::R))
            {
                player.ResetPlayer();
                WaveManager::GetInstance().ResetWaveManager();
                // GameLoop::GetInstance().gameState = GameState::Start;
                TimeManager::GetInstance().AdjustTimeScale(1.f);
                EnemyManager::GetInstance().Reset();
                enemyBullets.Reset();
                playerBullets.Reset();
                GameLoop::GetInstance().Intro(window);
            }
        }

        HandleGame(enemyBullets, playerBullets, player, deltaTime, window);
        GameDraw(enemyBullets, playerBullets, player, window);
    }
}

void HandleGame(BulletManager &bulletsEnemy, BulletManager &bulletsPlayer, Player &player, float deltaTime, sf::RenderWindow &window)
{
    player.movePlayer(deltaTime);
    player.pointAtMouse(window);
    player.Update(deltaTime);
    player.HandleCollisions();

    EnemyManager::GetInstance().update(deltaTime);

    bulletsEnemy.Update(deltaTime, window);
    bulletsPlayer.Update(deltaTime, window);

    bulletsEnemy.DestroyDeadBullets();
    bulletsPlayer.DestroyDeadBullets();
}

void GameDraw(BulletManager &bulletsEnemy, BulletManager &bulletsPlayer, Player &player, sf::RenderWindow &window)
{
    window.clear(sf::Color::Black);
    {
        GameLoop::GetInstance().DrawGameText(window);
        player.drawPlayer(player.shape, window);
        // player.drawDebugCollider(window);
        EnemyManager::GetInstance().draw(window);
        bulletsEnemy.Draw(window);
        bulletsPlayer.Draw(window);
        GameLoop::GetInstance().DrawIntroText(window);
        GameLoop::GetInstance().DrawDeathText(window);
    }
    window.display();
}