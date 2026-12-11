#pragma once

#include <vector>
#include "Enemy.h"
#include "BulletManager.h"

enum class EnemyPreset
{
    Dummy,
    SingleShooter02,
    Burster12,
    TylerOneMachineGun23,
    Sniper23,
    Shielded4,
    Boss3
};

class EnemyManager
{
public:
    static EnemyManager &GetInstance();
    EnemyManager(BulletManager &BulletManager, const EnemyManager &) = delete;
    EnemyManager &operator=(const EnemyManager &) = delete;
    void update(float dt);
    void draw(sf::RenderWindow &window);

    std::vector<Enemy *> GetEnemyList();
    void AddEnemyToList(Enemy *target);
    void RemoveEnemyToList(Enemy *target);
    EnemyStats SetEnemyStats(EnemyPreset preset);
    std::vector<ShieldSide> GetRandomShield(int min, int max = -1);
    void CreateEnemy(EnemyPreset index, sf::Vector2f position);
    void SetTarget(Player &target);
    void SetBulletManager(BulletManager &bullets);
    bool CheckEnemyLeft();
    void Reset();

protected:
    EnemyManager() = default;
    std::vector<Enemy *> enemyList;
    Player *_target = nullptr;
    BulletManager *_enemyBullets = nullptr;
};