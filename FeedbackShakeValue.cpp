#include "FeedbackShakeValue.h"
#include <cmath>

FeedbackShakeValue::FeedbackShakeValue(float power, float duration, float period) : _power(power), _duration(duration), _period(period)
{
}

void FeedbackShakeValue::Play()
{
	_timer = 0.f;
	_deltaValue = 0.f;
	_isPlaying = true;
}

void FeedbackShakeValue::Stop()
{
	_timer = 0.f;
	_deltaValue = 0.f;
	_isPlaying = false;
}

void FeedbackShakeValue::Update(float dt)
{
	if (_isPlaying)
	{
		_timer += dt;
		if (_timer < _duration)
		{
			float intervalTimer = _timer / _period;
			float ratio = sin(intervalTimer * 3.14f);
			_deltaValue = ratio * _power;
		}
		else 
		{
			Stop();
		}
	}
}

float FeedbackShakeValue::GetDeltaValue() const
{
	return _deltaValue;
}
