#include "GamePCH.h"
#include "TweenObject.h"
#include "Animation/TweenFuncs.h"

TweenObject::TweenObject()
{
	m_ElapsedTime = m_EndTime = m_EndValue = m_StartValue = 0;
	m_ModifiedValue = nullptr;
	m_TweenFunc = TweenFunc_Linear;
}

TweenObject::TweenObject(float startVal, float endVal, float endTime, float* modVal)
{
	m_StartValue = startVal;
	m_EndValue = endVal;
	m_EndTime = endTime;
	m_ElapsedTime = 0;
	m_ModifiedValue = modVal;

	m_TweenFunc = TweenFunc_Linear;
}

TweenObject::~TweenObject()
{

}

void TweenObject::Init(float startVal, float endVal, float endTime, float* modVal)
{
	m_StartValue = startVal;
	m_EndValue = endVal;
	m_EndTime = endTime;
	m_ElapsedTime = 0;
	m_ModifiedValue = modVal;
}

void TweenObject::Update(float delta)
{
	m_ElapsedTime += delta;
	if (m_ModifiedValue != nullptr && m_TweenFunc != nullptr)
	{
		(*m_ModifiedValue) = m_TweenFunc(m_StartValue, m_EndValue, m_ElapsedTime, m_EndTime);
	}
}

bool TweenObject::TweenEnded()
{
	return m_ElapsedTime > m_EndTime;
}

void TweenObject::SetTweenFunction(TweenFunction newFunc)
{
	m_TweenFunc = newFunc;
}
