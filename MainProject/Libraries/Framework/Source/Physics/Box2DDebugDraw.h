#ifndef __Box2DDebugDraw_H__
#define __Box2DDebugDraw_H__

#include "box2d/box2d.h"

namespace fw
{
    class Box2DDebugDraw : public b2Draw
    {
    protected:
        ShaderProgram* m_pShaderProgram;
        MyMatrix* m_pMatView;
        MyMatrix* m_pMatProj;

    public:
        Box2DDebugDraw(ShaderProgram* pShaderProgram, MyMatrix* pMatView, MyMatrix* pMatProj);
        ~Box2DDebugDraw();

        void SetViewProjMatrices(MyMatrix* pMatView, MyMatrix* pMatProj);

        virtual void Draw(const b2Vec2* vertices, int32 vertexCount, const b2Color& color, unsigned char alpha, int primitiveType);
        virtual void DrawPolygon(const b2Vec2* vertices, int32 vertexCount, const b2Color& color);
        virtual void DrawSolidPolygon(const b2Vec2* vertices, int32 vertexCount, const b2Color& color);
        virtual void DrawCircle(const b2Vec2& center, float radius, const b2Color& color);
        virtual void DrawSolidCircle(const b2Vec2& center, float radius, const b2Vec2& axis, const b2Color& color);
        virtual void DrawSegment(const b2Vec2& p1, const b2Vec2& p2, const b2Color& color);
        virtual void DrawTransform(const b2Transform& xf);

        /// Draw a point.
        virtual void DrawPoint(const b2Vec2& p, float size, const b2Color& color);
    };
}

#endif //__Box2DDebugDraw_H__
