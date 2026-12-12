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
        stats.bulletStats.speedBase = 1.f;
        break;

    case EnemyPreset::SingleShooter02:
        stats.BulletsPerBurst = 1;
        stats.bulletStats.speedBase = RandomNbBetween<float>(180.f, 260.f, true);
        stats.ShotCooldown = RandomNbBetween<float>(0.8f, 1.3f);
        stats.bulletStats.scale = RandomNbBetween<float>(20.f, 30.f, true);
        stats.ShieldThickness *= 1.2f;
        stats.bulletStats.bounceMax = 7;
        stats.bulletStats.speedMultiplier = -0.07f;
        break;

    case EnemyPreset::Burster12:
        stats.bulletStats.speedBase *= RandomNbBetween<float>(0.6f, 0.7f);
        stats.BulletsPerBurst = RandomNbBetween<int>(5, 8);
        stats.bulletStats.scale *= RandomNbBetween<float>(0.75f, 0.85f);
        stats.FireRate = RandomNbBetween<float>(0.07f, 0.18f);
        stats.ShotCooldown = RandomNbBetween<float>(1.0f, 1.8f);
        stats.bulletStats.bounceMax = 2;
        stats.bulletStats.speedMultiplier = -0.05f;
        break;

    case EnemyPreset::TylerOneMachineGun23:
        stats.bulletStats.speedBase *= RandomNbBetween<float>(0.6f, 0.75f);
        stats.BulletsPerBurst = RandomNbBetween<int>(15, 18);
        stats.FireRate = RandomNbBetween<float>(0.03f, 0.06f);
        stats.ShotCooldown = RandomNbBetween<float>(2.4f, 3.f);
        stats.bulletStats.scale *= RandomNbBetween<float>(0.75f, 0.85f);
        stats.ShieldLengthFactor *= RandomNbBetween<float>(0.5f, 0.6f);
        stats.ShieldThickness *= 0.8f;
        stats.ShieldGap *= 2.4f;
        stats.bulletStats.bounceMax = 1;
        stats.bulletStats.speedMultiplier = 0.5f;
        break;

    case EnemyPreset::Sniper23:
        stats.bulletStats.speedBase *= RandomNbBetween<float>(1.65f, 2.f);
        stats.BulletsPerBurst = 1;
        stats.ShotCooldown = RandomNbBetween<float>(2.8f, 4.f);
        stats.ShieldThickness *= 0.5f;
        stats.bulletStats.bounceMax = 4;
        stats.bulletStats.speedMultiplier = -0.2f;
        stats.bulletStats.scale *= 0.65f;
        break;

    case EnemyPreset::Shielded4:
        stats.bulletStats.speedBase *= RandomNbBetween<float>(0.5f, 0.67f);
        stats.bulletStats.speedMultiplier = 0.08f;
        stats.BulletsPerBurst = 7;
        stats.bulletStats.bounceMax = 2;
        stats.FireRate = RandomNbBetween<float>(0.7f, 1.2f);
        stats.ShotCooldown = RandomNbBetween<float>(3.2f, 3.8f);
        stats.bulletStats.scale *= RandomNbBetween<float>(0.75f, 0.87f);
        stats.ShieldGap *= 2.75f;
        stats.ShieldThickness *= RandomNbBetween<float>(2.4f, 3.4f);
        stats.ShieldLengthFactor *= RandomNbBetween<float>(1.7f, 2.1f);
        stats.BouncyShields = true;
        break;

    case EnemyPreset::Boss3:
        stats.bulletStats.speedBase *= RandomNbBetween<float>(0.45f, 0.6f);
        stats.bulletStats.speedMultiplier = 0.1f;
        stats.BulletsPerBurst = 65535;
        stats.FireRate = RandomNbBetween<float>(2.2f, 2.6f);
        stats.ShotCooldown = RandomNbBetween<float>(10.f, 15.f);
        stats.bulletStats.scale = RandomNbBetween<float>(50.f, 60.f, true);
        stats.ShieldThickness *= 4;
        break;

    default:
        stats.FireRate = 1.f;
        stats.BulletsPerBurst = 1;
        stats.bulletStats.speedBase = 1.f;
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
        // AVERAGE SIZE 30
    case EnemyPreset::SingleShooter02:
    {
        enemy = new Enemy(*_enemyBullets, SetEnemyStats(EnemyPreset::SingleShooter02), position,
                          RandomNbBetween<float>(28.f, 33.f, true), GetRandomShield(0, 2), *_target);
        break;
    }
    case EnemyPreset::Burster12:
    {
        enemy = new Enemy(*_enemyBullets, SetEnemyStats(EnemyPreset::Burster12), position,
                          RandomNbBetween<float>(27.f, 32.f, true), GetRandomShield(1, 2), *_target);
        enemy->SetShape(7);
        break;
    }
    case EnemyPreset::TylerOneMachineGun23:
    {
        enemy = new Enemy(*_enemyBullets, SetEnemyStats(EnemyPreset::TylerOneMachineGun23), position,
                          RandomNbBetween<float>(25.f, 30.f, true), GetRandomShield(2, 3), *_target);
        enemy->SetShape(10);
        break;
    }
    case EnemyPreset::Sniper23:
    {
        enemy = new Enemy(*_enemyBullets, SetEnemyStats(EnemyPreset::Sniper23), position,
                          RandomNbBetween<float>(18.f, 22.f, true), GetRandomShield(2, 3), *_target);
        enemy->SetShape(3);
        break;
    }
    case EnemyPreset::Shielded4:
    {
        enemy = new Enemy(*_enemyBullets, SetEnemyStats(EnemyPreset::Shielded4), position,
                          RandomNbBetween<float>(33.f, 36.f, true), GetRandomShield(4), *_target);
        enemy->SetShape(4);
        break;
    }
    case EnemyPreset::Boss3:
    {
        enemy = new Enemy(*_enemyBullets, SetEnemyStats(EnemyPreset::Boss3), position,
                          RandomNbBetween<float>(50.f, 60.f, true), GetRandomShield(3), *_target);
        break;
    }
    case EnemyPreset::Dummy:
    default:
    {
        enemy = new Enemy(*_enemyBullets, SetEnemyStats(EnemyPreset::Dummy), position,
                          30.f, {}, *_target);
        break;
    }
    }

    enemyList.push_back(enemy);
}

void EnemyManager::update(float dt)
{
    for (Enemy *e : enemyList)
    {
        e->Update(dt);
    }
}
void EnemyManager::draw(sf::RenderWindow &window)
{
    for (Enemy *e : enemyList)
    {
        e->Draw(window);
    }
};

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
    for (Enemy *each : enemyList)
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