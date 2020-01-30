#pragma once
#include <vector>

template <class Type> 
class ObjectPool
{
protected:
    std::vector<Type> m_Objects;

public:
    Type GetObjectFromPool()
    {
        Type obj = m_Objects.back();
        m_Objects.pop_back();
        return obj;
    }

    void ReturnObjectToPool(Type obj)
    {
        m_Objects.push_back(obj);
    }
};