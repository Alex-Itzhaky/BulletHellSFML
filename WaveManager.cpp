#include "WaveManager.h"

void WaveManager::CreateWave()
{
	int enemyCount = GetRandomEnemyCount();
	if (IsBossWave())
	{
		CreateEnemyList(enemyCount - 1);
		CreatePositionList(enemyCount - 1);
	}
	else 
	{
		CreateEnemyList(enemyCount);
		CreatePositionList(enemyCount);
	}

	UpdateWaveParams();
}

void WaveManager::SpawnWave()
{
	if (IsBossWave())
	{
		EnemyManager::GetInstance().CreateEnemy(EnemyPreset::Boss3, GetRandomPosition());
	}
	for (int i = 0; i < _toSpawn.size(); i++)
	{
		EnemyManager::GetInstance().CreateEnemy(_toSpawn[i], _positions[i]);
	}
}

void WaveManager::SpawnTutorialWave()
{
	EnemyManager::GetInstance().CreateEnemy(EnemyPreset::Dummy, GetRandomPosition());
}

void WaveManager::ResetWaveManager()
{
	_waveCount = 1;
	_baseEnemyCount = 1;
}

WaveManager& WaveManager::GetInstance()
{
	static WaveManager waveManager;
	return waveManager;
}

int WaveManager::GetTotalWeight()
{
	int result = 0;
	for (const auto& p : _weightValues)
	{
		switch (p.first)
		{
		case EnemyPreset::SingleShooter02:
			if (_waveCount < EnemySpawnData::SingleShooterWave)
			{
				continue;
			}
			break;
		case EnemyPreset::Burster12:
			if (_waveCount < EnemySpawnData::Burster)
			{
				continue;
			}
			break;
		case EnemyPreset::Shielded4:
			if (_waveCount < EnemySpawnData::SniperShield)
			{
				continue;
			}
			break;
		case EnemyPreset::Sniper23:
			if (_waveCount < EnemySpawnData::SniperShield)
			{
				continue;
			}
			break;
		case EnemyPreset::TylerOneMachineGun12:
			if (_waveCount < EnemySpawnData::MachineGun)
			{
				continue;
			}
			break;
		case EnemyPreset::Dummy:
			std::cout << "WARNING ! Pas de Dummy dans le WaveManager !" << '\n';
			return result;
		default:
			continue;
			break;
		}

		result += p.second;
	}
}

bool WaveManager::IsBossWave()
{
	return _waveCount % _bossWaveCount == 0;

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
	int random = rand() % (totalWeight + 1);
	if (random <= usables[EnemyPreset::SingleShooter02])
	{
		return EnemyPreset::SingleShooter02;
	}
	if (random <= usables[EnemyPreset::Burster12])
	{
		return EnemyPreset::Burster12;
	}
	if (random <= usables[EnemyPreset::Sniper23])
	{
		return EnemyPreset::Sniper23;
	}
	if (random <= usables[EnemyPreset::Shielded4])
	{
		return EnemyPreset::Shielded4;
	}
	return EnemyPreset::TylerOneMachineGun12;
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

	return { minX + (randomX * xDiff), minY + (randomY * yDiff) };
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






