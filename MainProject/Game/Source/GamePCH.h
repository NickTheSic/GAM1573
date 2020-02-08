#ifndef __GamePCH_H__
#define __GamePCH_H__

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

typedef char flagSize; //Custom type in case I start using more than 8 bytes of a char

static int ScreenSizeWidth;
static int ScreenSizeHeight;

static float WATERSCENE_AMPLITUDE = 1;

#define SafeDelete(p) do{ if (p != nullptr){delete p;} p = nullptr;} while(false);

#endif //__GamePCH_H__
