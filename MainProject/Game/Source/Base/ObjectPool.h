#pragma once
#include <vector>

template <class Type> 
class ObjectPool
{
protected:
    std::vector<Type> m_Objects;

public:
    virtual Type GetObjectFromPool()
    {
        if (m_Objects.empty())
        {
            return nullptr;
        }
        Type obj = m_Objects.back();
        if (dynamic_cast<GameObject*>(obj)) //Hopefullly wrapping this helps
            obj->Activate(); //TODO: Note this couold break if object ppool has something other than a gameobject
        m_Objects.pop_back();
        return obj;
    }

    Type GetObjectFromPool(int index)
    {
        if (m_Objects.empty())
        {
            return nullptr;
        }
        return m_Objects.at(index);
    }

    Type operator [](int index)
    {
        return m_Objects[index];
    }

    void ReturnObjectToPool(Type obj)
    {
        if (dynamic_cast<GameObject*>(obj)) //hopefully wrapping this helps
        {
            obj->Deactivate(); //TODO: Note this couold break if object ppool has something other than a gameobject
            obj->ObjectPoolOwner(this); //TODO: Note this wont work on not gameobjects
        }
        m_Objects.push_back(obj);
    }

    void ClearPool()
    {
        for (Type t : m_Objects)
        {
            if (t != nullptr)
            {
                delete t;
            }
        }
        m_Objects.clear();
    }

    size_t PoolSize()
    {
        return m_Objects.size();
    }

};

#include "GameObjects/GameObject.h"
//GameObject pool for game objects
class GameObjectPool : public ObjectPool<GameObject*>
{
public:
    GameObject* GetObjectFromPool()
    {
        if (m_Objects.empty())
        {
            return nullptr;
        }
        GameObject* obj = m_Objects.back();
        obj->Activate(); 
        m_Objects.pop_back();
        return obj;
    }

    void ReturnObjectToPool(GameObject* obj)
    {
        obj->Deactivate();
        obj->ObjectPoolOwner(this);
       
        m_Objects.push_back(obj);
    }
};
