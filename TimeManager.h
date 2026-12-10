#pragma once

class TimeManager
{
public :
	static TimeManager& GetInstance();
	void AdjustTimeScale(float value);

	float timeScale = 1;
};