#pragma once
class FeedbackShakeValue
{
public:
	FeedbackShakeValue(float power, float duration, float period);
	void Play();
	void Stop();
	void Update(float dt);
	float GetDeltaValue() const;
private:
	const float MATH_PI = 3.14159f;
	bool _isPlaying = false;
	float _power;
	float _duration;
	float _timer = 0.f;
	float _period;

	float _deltaValue = 0.f;
};

