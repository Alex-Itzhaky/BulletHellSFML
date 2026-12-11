#pragma once
#include "Enemy.h"
#include <string>
#include <vector>
#include <map>
#include "EnemyManager.h"


struct EnemySpawnData
{
	static const int SingleShooterWave = 1;
	static const int Burster = 2;
	static const int SniperShield = 4;
	static const int MachineGun = 6;
};

class WaveManager
{
public:
	//firerate, bursts, cooldown, shields -> définis dans enemyManager
	//Je décide du point de spawn et preset d'ennemi
	void CreateWave();
	void SpawnWave();
	void SpawnTutorialWave();
	void ResetWaveManager();
	static WaveManager& GetInstance();
private:
	std::vector<EnemyPreset> _toSpawn;
	std::vector<sf::Vector2f> _positions;
	int _waveCount = 1;
	int _baseEnemyCount = 1;
	int _bossWaveCount = 5;
	bool _isBossWave = false;

	float _margin = 200.f;
	sf::Vector2f _spawnArea = {1280.f - _margin, 720.f - _margin};
	sf::Vector2f _spawnOrigin = { (1280.f - _margin) / 2.f, (720.f - _margin) / 2.f };
	
	std::map<EnemyPreset, int> _weightValues = {
		{EnemyPreset::SingleShooter02, 100},
		{EnemyPreset::Burster12, 80},
		{EnemyPreset::TylerOneMachineGun12, 60},
		{EnemyPreset::Sniper23, 70},
		{EnemyPreset::Shielded4, 70}
	};

	int GetTotalWeight();
	bool IsBossWave();
	int GetRandomEnemyCount();
	EnemyPreset GetRandomEnemyPreset();
	sf::Vector2f GetRandomPosition();
	void AddPreset(EnemyPreset preset);
	void AddPosition(sf::Vector2f pos);
	void UpdateWaveParams();
	void CreatePositionList(int enemyCount);
	void CreateEnemyList(int count);
};

