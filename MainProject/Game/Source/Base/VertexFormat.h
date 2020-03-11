#ifndef __VertexFormat_H__
#define __VertexFormat_H__

struct VertexFormat
{
    vec3 pos;
    ColorByte color;
    vec2 uv;
    vec3 norm;

    VertexFormat()
    {
        pos.Set( 0, 0, 0 );
        color.Set( 255, 255, 255, 255 );
        uv.Set( 0, 0 );
        norm.Set(-1,-1,-1);
    }

    VertexFormat(vec3 npos, ColorByte ncolor, vec2 nuv)
    {
        pos = npos;
        color = ncolor;
        uv = nuv;
        norm.Set(-1,-1,-1);
    }

    VertexFormat(vec3 npos, ColorByte ncolor, vec2 nuv, vec3 anorm)
    {
        pos = npos;
        color = ncolor;
        uv = nuv;
        norm = anorm;
    }

};

#endif //__VertexFormat_H__

