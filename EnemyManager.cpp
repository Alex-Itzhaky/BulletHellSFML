#include "EnemyManager.h"
#include "GameLoop.h"
#include <algorithm>
#include <cstdlib>
#include <cmath>
#include <type_traits>
#include <iostream>

std::vector<Enemy *> EnemyManager::GetEnemyList()
{
    return enemyList;
}

void EnemyManager::AddEnemyToList(Enemy *target)
{
    enemyList.push_back(target);
}

void EnemyManager::RemoveEnemyToList(Enemy *target)
{
    enemyList.erase(std::remove(enemyList.begin(), enemyList.end(), target), enemyList.end());
    if (CheckEnemyLeft())
    {
        GameLoop::GetInstance().WaveTransition();
    }
}

template <typename T = float>
T RandomNbBetween(float min, float max, bool roundUp = std::is_integral_v<T>)
{
    if (min > max)
        std::swap(min, max);

    if (roundUp || std::is_integral_v<T>)
    {
        int iMin = static_cast<int>(std::ceil(min));
        int iMax = static_cast<int>(std::ceil(max));
        return static_cast<T>(iMin + (rand() % (iMax - iMin + 1)));
    }

    float t = static_cast<float>(rand()) / static_cast<float>(RAND_MAX);
    return static_cast<T>(min + t * (max - min));
}

EnemyStats EnemyManager::SetEnemyStats(EnemyPreset preset)
{
    EnemyStats stats{};

    switch (preset)
    {
    case EnemyPreset::Dummy:
        stats.BulletsPerBurst = 0;
        stats.BulletSpeed = 1.f;
        break;

    case EnemyPreset::SingleShooter02:
        stats.BulletsPerBurst = 1;
        stats.ShotCooldown = RandomNbBetween<float>(0.75f, 2.f);
        stats.BulletScale = RandomNbBetween<float>(20.f, 40.f, true);
        stats.BulletSpeed = RandomNbBetween<float>(50.f, 150.f, true);
        break;

    case EnemyPreset::Burster12:
        stats.BulletSpeed *= RandomNbBetween<float>(0.8f, 1.1f);
        stats.BulletsPerBurst = RandomNbBetween<int>(5, 8);
        stats.FireRate = RandomNbBetween<float>(0.05f, 0.1f);
        stats.ShotCooldown = RandomNbBetween<float>(0.5f, 1.f);
        break;

    case EnemyPreset::TylerOneMachineGun12:
        stats.BulletSpeed *= RandomNbBetween<float>(0.7f, 0.9f);
        stats.BulletsPerBurst = RandomNbBetween<int>(25, 40);
        stats.FireRate = RandomNbBetween<float>(0.04f, 0.08f);
        stats.ShotCooldown = RandomNbBetween<float>(2.f, 5.f);
        stats.BulletScale *= RandomNbBetween<float>(0.8f, 0.9f);
        break;

    case EnemyPreset::Sniper23:
        stats.BulletSpeed *= RandomNbBetween<float>(1.7f, 2.5f);
        stats.BulletsPerBurst = 1;
        stats.ShotCooldown = RandomNbBetween<float>(1.f, 1.5f);
        break;

    case EnemyPreset::Shielded4:
        stats.BulletSpeed *= RandomNbBetween<float>(0.85f, 1.1f);
        stats.BulletsPerBurst = RandomNbBetween<int>(4, 6);
        stats.FireRate = RandomNbBetween<float>(0.5f, 1.f);
        stats.ShotCooldown = RandomNbBetween<float>(1.5f, 3.f);
        stats.BulletScale *= RandomNbBetween<float>(0.8f, 0.9f);
        stats.ShieldGap *= 0.7f;
        stats.ShieldThickness *= RandomNbBetween<float>(2.f, 3.f);
        stats.ShieldLengthFactor *= RandomNbBetween<float>(1.3f, 2.f);
        break;

    case EnemyPreset::Boss3:
        stats.BulletSpeed *= RandomNbBetween<float>(0.6f, 0.8f);
        stats.BulletsPerBurst = 65535;
        stats.FireRate = RandomNbBetween<float>(1.f, 1.5f);
        stats.ShotCooldown = RandomNbBetween<float>(2.f, 3.f);
        stats.BulletScale = RandomNbBetween<float>(100.f, 200.f, true);
        break;

    default:
        stats.FireRate = 1.f;
        stats.BulletsPerBurst = 1;
        stats.BulletSpeed = 1.f;
        stats.ShotCooldown = 1.f;
        break;
    }

    return stats;
}

std::vector<ShieldSide> EnemyManager::GetRandomShield(int min, int max)
{
    if (max == -1)
        max = min;

    if (min < 0 || max > 4 || min > max)
        return {};

    std::vector<ShieldSide> sides = {
        ShieldSide::Top,
        ShieldSide::Bottom,
        ShieldSide::Left,
        ShieldSide::Right};

    for (int i = static_cast<int>(sides.size()) - 1; i > 0; --i)
    {
        int j = rand() % (i + 1);
        std::swap(sides[i], sides[j]);
    }

    int count = min + (rand() % (max - min + 1));
    sides.resize(count);
    return sides;
}

void EnemyManager::CreateEnemy(EnemyPreset index, sf::Vector2f position)
{
    Enemy *enemy = nullptr;

    if (_enemyBullets == nullptr || _target == nullptr)
    {
        std::cout << "No BulletManager or Target found" << std::endl;
        return;
    }
    switch (index)
    {
    case EnemyPreset::SingleShooter02:
    {
        enemy = new Enemy(*_enemyBullets, SetEnemyStats(EnemyPreset::SingleShooter02), position, RandomNbBetween<float>(30.f, 35.f, true),
                          GetRandomShield(0, 2), *_target);
        break;
    }
    case EnemyPreset::Burster12:
    {
        enemy = new Enemy(*_enemyBullets, SetEnemyStats(EnemyPreset::Burster12), position, 30.f,
                          GetRandomShield(1, 2), *_target);
        break;
    }
    case EnemyPreset::TylerOneMachineGun12:
    {
        enemy = new Enemy(*_enemyBullets, SetEnemyStats(EnemyPreset::TylerOneMachineGun12), position, 30.f,
                          GetRandomShield(1, 2), *_target);
        break;
    }
    case EnemyPreset::Sniper23:
    {
        enemy = new Enemy(*_enemyBullets, SetEnemyStats(EnemyPreset::Sniper23), position, RandomNbBetween<float>(20.f, 25.f, true),
                          GetRandomShield(2, 3), *_target);
        break;
    }
    case EnemyPreset::Shielded4:
    {
        enemy = new Enemy(*_enemyBullets, SetEnemyStats(EnemyPreset::Shielded4), position, RandomNbBetween<float>(27.f, 33.f, true),
                          GetRandomShield(4), *_target);
        break;
    }
    case EnemyPreset::Boss3:
    {
        enemy = new Enemy(*_enemyBullets, SetEnemyStats(EnemyPreset::Boss3), position, 35.f,
                          GetRandomShield(3), *_target);
        break;
    }
    case EnemyPreset::Dummy:
    default:
    {
        enemy = new Enemy(*_enemyBullets, SetEnemyStats(EnemyPreset::Dummy), position, 30.f,
                          {}, *_target);
        break;
    }
    }

    enemyList.push_back(enemy);
}

void EnemyManager::update(float dt) 
{
    for (Enemy* e : enemyList)
    {
        e->Update(dt);
    }
}
void EnemyManager::draw(sf::RenderWindow& window)
{
    for (Enemy* e : enemyList)
    {
        e->Draw(window);
    }
}
;

void EnemyManager::SetTarget(Player &target)
{
    _target = &target;
}

void EnemyManager::SetBulletManager(BulletManager &bullets)
{
    _enemyBullets = &bullets;
}

bool EnemyManager::CheckEnemyLeft()
{
    std::cout << enemyList.size();
    return enemyList.empty();
}

void EnemyManager::Reset()
{
    for (Enemy* each : enemyList)
    {
        delete each;
    }
    enemyList.clear();
}

EnemyManager &EnemyManager::GetInstance()
{
    static EnemyManager instance;
    return instance;
}