#pragma once

#include "../../Libraries/Framework/Source/FrameworkPCH.h"

typedef fw::Vector2 vec2;
typedef fw::Vector3 vec3;
typedef fw::Vector2Int ivec2;
typedef fw::Vector3Int ivec3;
typedef fw::MyMatrix mat4;
typedef fw::ColorByte ColorByte;
typedef fw::IPhysicsBody IPhysicsBody;
typedef fw::IPhysicsWorld IPhysicsWorld;
typedef fw::ShaderProgram ShaderProgram;
typedef fw::Texture Texture;

typedef char character;

typedef char flagSize; //Custom type in case I start using more than 8 bytes of a char

int ScreenSizeWidth;
int ScreenSizeHeight;

#if _DEBUG
#define SafeDelete(p) do{ if (p != nullptr){delete p;} p = nullptr;} while(false);
#else
#define SafeDelete(p) do{delete p; p = nullptr;}while(0);
#endif

#define ASYNC 0

#define DBG_TODO 0
#if DBG_TODO
#define TODO(exp) assert(false && exp);
#else
#define TODO(exp) ;
#endif


TODO("Making the Function pointer here I Guess");

typedef float (*TweenFunction)(float start, float range, double elapsedtime, double maxtime);
typedef bool (*EndTweenFunction) ();

constexpr int MaxParticles = 5;