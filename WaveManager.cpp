#include "WaveManager.h"
#include "CollisionManager.h"
#include "Player.h"

void WaveManager::InitTarget(Player* target)
{
	_target = target;
}

void WaveManager::CreateWave()
{
	_isBossWave = IsBossWave();
	int enemyCount = GetRandomEnemyCount();
	int mobCount = _isBossWave ? std::max(0, enemyCount - 1) : enemyCount;

	CreateEnemyList(mobCount);
	CreatePositionList(mobCount);
}

void WaveManager::SpawnWave()
{
	if (_isBossWave)
	{
		EnemyManager::GetInstance().CreateEnemy(EnemyPreset::Boss3, GetRandomPosition());
	}
	for (size_t i = 0; i < _toSpawn.size(); i++)
	{
		EnemyManager::GetInstance().CreateEnemy(_toSpawn[i], _positions[i]);
	}

	UpdateWaveParams();
}

void WaveManager::SpawnTutorialWave()
{
	EnemyManager::GetInstance().CreateEnemy(EnemyPreset::Dummy, GetRandomPosition());
}

void WaveManager::ResetWaveManager()
{
	_waveCount = 1;
	_baseEnemyCount = 1;
	_isBossWave = false;
	_toSpawn.clear();
	_positions.clear();
}

WaveManager &WaveManager::GetInstance()
{
	static WaveManager waveManager;
	return waveManager;
}

int WaveManager::GetTotalWeight()
{
	int result = 0;
	for (const auto &p : _weightValues)
	{
		switch (p.first)
		{
		case EnemyPreset::SingleShooter02:
			if (_waveCount < EnemySpawnData::SingleShooterWave)
				continue;
			break;
		case EnemyPreset::Burster12:
			if (_waveCount < EnemySpawnData::Burster)
				continue;
			break;
		case EnemyPreset::Shielded4:
		case EnemyPreset::Sniper23:
			if (_waveCount < EnemySpawnData::SniperShield)
				continue;
			break;
		case EnemyPreset::TylerOneMachineGun12:
			if (_waveCount < EnemySpawnData::MachineGun)
				continue;
			break;
		case EnemyPreset::Dummy:
			std::cout << "WARNING ! Pas de Dummy dans le WaveManager !" << '\n';
			continue;
		default:
			continue;
		}

		result += p.second;
	}
	return result;
}

bool WaveManager::IsBossWave()
{
	return _waveCount > 0 && (_waveCount % _bossWaveCount == 0);
}

int WaveManager::GetRandomEnemyCount()
{
	int result = _baseEnemyCount;
	float chance = 0.f;
	switch (_waveCount % 5)
	{
	case 0:
		chance = 0.f;
		break;
	case 1:
		chance = 0.2f;
		break;
	case 2:
		chance = 0.4f;
		break;
	case 3:
		chance = 0.6f;
		break;
	case 4:
		chance = 0.8f;
		break;
	default:
		break;
	}

	float random = (float)rand() / RAND_MAX;
	if (random < chance)
	{
		result++;
	}
	result = std::min(result, 7);
	return result;
}

EnemyPreset WaveManager::GetRandomEnemyPreset()
{
	std::map<EnemyPreset, int> usables;

	if (_waveCount >= EnemySpawnData::SingleShooterWave)
		usables[EnemyPreset::SingleShooter02] = _weightValues[EnemyPreset::SingleShooter02];
	if (_waveCount >= EnemySpawnData::Burster)
		usables[EnemyPreset::Burster12] = _weightValues[EnemyPreset::Burster12];
	if (_waveCount >= EnemySpawnData::SniperShield)
		usables[EnemyPreset::Sniper23] = _weightValues[EnemyPreset::Sniper23];
	if (_waveCount >= EnemySpawnData::SniperShield)
		usables[EnemyPreset::Shielded4] = _weightValues[EnemyPreset::Shielded4];
	if (_waveCount >= EnemySpawnData::MachineGun)
		usables[EnemyPreset::TylerOneMachineGun12] = _weightValues[EnemyPreset::TylerOneMachineGun12];

	int totalWeight = GetTotalWeight();
	if (totalWeight <= 0)
		return EnemyPreset::SingleShooter02;

	int random = rand() % totalWeight;
	int cumulative = 0;
	for (const auto &entry : usables)
	{
		cumulative += entry.second;
		if (random < cumulative)
			return entry.first;
	}

	return EnemyPreset::SingleShooter02;
}

sf::Vector2f WaveManager::GetRandomPosition()
{
	float minX = _spawnOrigin.x - _spawnArea.x / 2.f;
	float maxX = _spawnOrigin.x + _spawnArea.x / 2.f;
	float minY = _spawnOrigin.y - _spawnArea.y / 2.f;
	float maxY = _spawnOrigin.y + _spawnArea.y / 2.f;

	float randomX = (float)rand() / (float)RAND_MAX;
	float randomY = (float)rand() / (float)RAND_MAX;
	float xDiff = maxX - minX;
	float yDiff = maxY - minY;

	sf::Vector2f playerPos = _target->GetPosition();
	sf::Vector2f enemyPos = { minX + (randomX * xDiff), minY + (randomY * yDiff) };

	float margin = 60.f;

	while (std::sqrt(((playerPos.x - enemyPos.x) * (playerPos.x - enemyPos.x)) + ((playerPos.y - enemyPos.y) * (playerPos.y - enemyPos.y))) <= margin)
	{
		randomX = (float)rand() / (float)RAND_MAX;
		randomY = (float)rand() / (float)RAND_MAX;
		xDiff = maxX - minX;
		yDiff = maxY - minY;

		enemyPos = { minX + (randomX * xDiff), minY + (randomY * yDiff) };
	}

	return enemyPos;
}

void WaveManager::UpdateWaveParams()
{
	_waveCount++;
	if (_waveCount % 5 == 0)
	{
		_baseEnemyCount++;
	}
}

void WaveManager::CreatePositionList(int enemyCount)
{
	_positions.clear();

	for (int i = 0; i < enemyCount; i++)
	{
		_positions.push_back(GetRandomPosition());
	}
}

void WaveManager::CreateEnemyList(int count)
{
	_toSpawn.clear();

	for (int i = 0; i < count; i++)
	{
		_toSpawn.push_back(GetRandomEnemyPreset());
	}
}

void WaveManager::DrawDebug(sf::RenderWindow& window)
{
	sf::CircleShape shape(_margin);
	shape.setFillColor(sf::Color::Transparent);
	shape.setOutlineThickness(2.f);
	shape.setOutlineColor(sf::Color::Green);
	shape.setOrigin(_target->GetPosition());
	shape.setPosition(_target->GetPosition());
}
