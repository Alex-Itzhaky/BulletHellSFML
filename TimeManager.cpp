#include "TimeManager.h"

TimeManager& TimeManager::GetInstance()
{
	static TimeManager instance;
	return instance;
}

void TimeManager::AdjustTimeScale(float value)
{
	timeScale = value;
}
