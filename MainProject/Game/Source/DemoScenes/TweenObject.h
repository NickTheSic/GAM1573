#pragma once

class TweenObject
{
public:
	TweenObject();
	TweenObject(float startVal, float endVal, float endTime, float* modVal);
	~TweenObject();

	void Init(float startVal, float endVal, float endTime, float* modVal);
	void Update(float delta);
	bool TweenEnded();

	void SetTweenFunction(TweenFunction newFunc);

	float* m_ModifiedValue;

	float m_StartValue;
	float m_EndValue;

	float m_EndTime;
	float m_ElapsedTime;

	TweenFunction m_TweenFunc;

};

