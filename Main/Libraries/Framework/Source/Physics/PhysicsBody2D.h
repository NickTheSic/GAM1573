#pragma once
#include "IPhysicsBody.h"

namespace fw
{
    class PhysicsBody2D : public IPhysicsBody
    {
    public:
        PhysicsBody2D();
        virtual ~PhysicsBody2D();
    };
}