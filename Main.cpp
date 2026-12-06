// ProjectGeometry.cpp : Ce fichier contient la fonction 'main'. L'exécution du programme commence et se termine à cet endroit.
//
#include <SFML/Graphics.hpp>
#include <iostream>
#include "Player.h"
#include "Enemy.h"
#include "BulletManager.h"
#include "CollisionManager.h"

void HandleGame(BulletManager& bulletsEnemy, Player& player, Enemy& enemy, float deltaTime, sf::RenderWindow& window);
void GameDraw(BulletManager& bulletsEnemy, Player& player, Enemy& enemy, float deltaTime, sf::RenderWindow& window);

int main()
{
    sf::RenderWindow window(sf::VideoMode({ 1280, 720 }), "Game");
    sf::Clock clock;

    CollisionManager collisionManager;
    BulletManager enemyBullets;
    Player player;

    EnemyStats defaultStats;
    Enemy enemy(enemyBullets, defaultStats, { 200.f, 200.f }, 30.f, { ShieldSide::Top }, player);

    while (window.isOpen())
    {
        float deltaTime = clock.restart().asSeconds();

        while (const auto event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                window.close();
        }

        // Execute every frame

        HandleGame(enemyBullets, player, enemy, deltaTime, window);
        GameDraw(enemyBullets, player, enemy, deltaTime, window);
    }
}

void HandleGame(BulletManager& bulletsEnemy, Player& player, Enemy& enemy, float deltaTime, sf::RenderWindow& window)
{
    player.movePlayer(deltaTime);
    player.pointAtMouse(window);
    player.KillPlayer();
    enemy.Update(deltaTime);
    bulletsEnemy.Update(deltaTime);
}

void GameDraw(BulletManager& bulletsEnemy, Player& player, Enemy& enemy, float deltaTime, sf::RenderWindow& window)
{
    window.clear();
    {
        player.drawPlayer(player.shape, window);
        player.drawDebugCollider(window);
        enemy.Draw(window);
        bulletsEnemy.Draw(window);
    }
    window.display();
}

// Exécuter le programme : Ctrl+F5 ou menu Déboguer > Exécuter sans débogage
// Déboguer le programme : F5 ou menu Déboguer > Démarrer le débogage

// Astuces pour bien démarrer : 
//   1. Utilisez la fenêtre Explorateur de solutions pour ajouter des fichiers et les gérer.
//   2. Utilisez la fenêtre Team Explorer pour vous connecter au contrôle de code source.
//   3. Utilisez la fenêtre Sortie pour voir la sortie de la génération et d'autres messages.
//   4. Utilisez la fenêtre Liste d'erreurs pour voir les erreurs.
//   5. Accédez à Projet > Ajouter un nouvel élément pour créer des fichiers de code, ou à Projet > Ajouter un élément existant pour ajouter des fichiers de code existants au projet.
//   6. Pour rouvrir ce projet plus tard, accédez à Fichier > Ouvrir > Projet et sélectionnez le fichier .sln.
