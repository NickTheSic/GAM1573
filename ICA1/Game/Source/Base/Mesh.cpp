#include "GamePCH.h"

#include "Base/Mesh.h"
#include "Base/VertexFormat.h"
#include "GameObjects/Camera.h"
#include "GameObjects/GameObject.h"
#include "Light.h"

using namespace fw;

Mesh::Mesh()
{
    m_VBO = 0;

    m_PrimitiveType = -1;
    m_NumVerts = 0;
}
    
Mesh::~Mesh()
{
    glDeleteBuffers( 1, &m_VBO );
}

void Mesh::Init(VertexFormat* pVerts, int numVerts, unsigned int* pIndices, int numIndices, GLenum primitiveType, GLenum usage)
{
    m_NumVerts = numVerts;
    m_NumIndices = numIndices;
    m_PrimitiveType = primitiveType;

    // Generate and fill buffer with our vertex attributes.
    glGenBuffers( 1, &m_VBO );
    glBindBuffer( GL_ARRAY_BUFFER, m_VBO );
    glBufferData( GL_ARRAY_BUFFER, sizeof(VertexFormat)*numVerts, pVerts, usage );

    // Generate and fill buffer with our indices.
    if( pIndices )
    {
        glGenBuffers( 1, &m_IBO );
        glBindBuffer( GL_ELEMENT_ARRAY_BUFFER, m_IBO );
        glBufferData( GL_ELEMENT_ARRAY_BUFFER, sizeof(GLuint)*numIndices, pIndices, usage );
    }
}

void Mesh::Init(VertexFormat* pVerts, unsigned int numVerts, GLenum primitiveType)
{
    Init( pVerts, numVerts, nullptr, 0, primitiveType, GL_STATIC_DRAW );
}

void SetUniformMatrix(ShaderProgram* pShader, char* name, mat4* pMat)
{
    GLint location = glGetUniformLocation( pShader->GetProgram(), name );
    if( location != -1 )
    {
        glUniformMatrix4fv( location, 1, false, &pMat->m11 );
    }
}

void Mesh::Draw(Camera* pCamera, ShaderProgram* pShader, mat4* worldMat, fw::Texture* pTexture, Light* lightCol)
{
    assert( m_PrimitiveType != -1 );
    assert( m_NumVerts != 0 );

    // Setup attributes.
    glBindBuffer( GL_ARRAY_BUFFER, m_VBO );
    glBindBuffer( GL_ELEMENT_ARRAY_BUFFER, m_IBO );

    GLint locPosition = glGetAttribLocation( pShader->GetProgram(), "a_Position" );
    if( locPosition != -1 )
    {
        glVertexAttribPointer( locPosition, 3, GL_FLOAT, GL_FALSE, 36, (void*)0 );
        glEnableVertexAttribArray( locPosition );
    }

    GLint locColor = glGetAttribLocation( pShader->GetProgram(), "a_Color" );
    if( locColor != -1 )
    {
        glVertexAttribPointer( locColor, 4, GL_UNSIGNED_BYTE, GL_TRUE, 36, (void*)12 );
        glEnableVertexAttribArray( locColor );
    }

    GLint locUV = glGetAttribLocation( pShader->GetProgram(), "a_UV" );
    if( locUV != -1 )
    {
        glVertexAttribPointer( locUV, 2, GL_FLOAT, GL_FALSE, 36, (void*)16 );
        glEnableVertexAttribArray( locUV );
    }

    GLint locNorm = glGetAttribLocation(pShader->GetProgram(), "a_Normal");
    if (locNorm != -1)
    {
        glVertexAttribPointer(locNorm, 3, GL_FLOAT, GL_FALSE, 36, (void*)24);
        glEnableVertexAttribArray(locNorm);
    }

    // Enable shader and setup uniforms.
    glUseProgram( pShader->GetProgram() );

    SetUniformMatrix( pShader, "u_WorldMat", worldMat );
    SetUniformMatrix( pShader, "u_ViewMat", pCamera->GetView() );
    SetUniformMatrix( pShader, "u_ProjMat", pCamera->GetProj() );
    //SetUniformTexture( "u_Texture", 0, pTexture->GetTextureID() );
    //SetUniform1f( "u_Time", fw::GetSystemTimeSinceGameStart() );

    GLint uLightCol = glGetUniformLocation(pShader->GetProgram(), "u_LightColor");
    if (uLightCol != -1)
    {
        glUniform3fv(uLightCol, 1, &lightCol->Color[0] );
    }

    GLint uLightPos = glGetUniformLocation(pShader->GetProgram(), "u_LightPosition");
    if (uLightPos != -1)
    {
        glUniform3fv(uLightPos, 1, &lightCol->LightPosition[0]);
    }

    GLint u_Time = glGetUniformLocation( pShader->GetProgram(), "u_Time" );
    if( u_Time != -1 )
    {
        glUniform1f( u_Time, (float)fw::GetSystemTimeSinceGameStart() );
    }

    // Setup the texture.
    int textureUnit = 0;
    glActiveTexture( GL_TEXTURE0 + textureUnit );
    glBindTexture( GL_TEXTURE_2D, pTexture->GetTextureID() );
    GLint uTexture = glGetUniformLocation( pShader->GetProgram(), "u_Texture" );
    if( uTexture != -1 )
    {
        glUniform1i( uTexture, textureUnit );
    }

    // Draw.
    if( m_NumIndices == 0 )
    {
        glDrawArrays( m_PrimitiveType, 0, m_NumVerts );   
    }
    else
    {
        glDrawElements( m_PrimitiveType, m_NumIndices, GL_UNSIGNED_INT, nullptr );
    }
}

void Mesh::CreateBox(vec2 size, vec2 offset)
{
    // ATM this can only be called once, so we assert if it's called again with a VBO already allocated.
    assert( m_VBO == 0 );

    ColorByte Red(255, 0, 0, 255);
    ColorByte Blue(0, 0, 255, 0);
    ColorByte Green(0, 255, 0, 255);
    ColorByte Clear(255,255,255, 0);

    VertexFormat vertexAttributes[] =
    {
        VertexFormat( vec2( -size.x/2, -size.y/2 ) + offset, Red, vec2( 0.0f, 0.0f )  , vec3(0,0,-1) ),
        VertexFormat( vec2( -size.x/2,  size.y/2 ) + offset, Blue, vec2( 0.0f, 1.0f ) , vec3(0,0,-1) ),
        VertexFormat( vec2(  size.x/2,  size.y/2 ) + offset, Green, vec2( 1.0f, 1.0f ), vec3(0,0,-1) ),
        VertexFormat( vec2(  size.x/2, -size.y/2 ) + offset, Clear, vec2( 1.0f, 0.0f ), vec3(0,0,-1) ),
    };

    unsigned int indices[6] = { 0,2,1, 0,3,2 };

    Init( vertexAttributes, 4, indices, 6, GL_TRIANGLES, GL_STATIC_DRAW );
}

void Mesh::CreateCube(vec3 size, float uvDivision)
{
    ColorByte red(255, 0, 0, 255);

    float uvinc = 1.f / uvDivision; //UV Increment

    const int vf = 24;
    constexpr float val = 1;
    VertexFormat vertexAttributes[vf] =
    {
        //Bottom Face?
           VertexFormat(vec3(-size.x / 2, -size.y / 2, -size.z / 2), red, vec2(0.0f,0.f), vec3(0)),      //0
           VertexFormat(vec3(-size.x / 2, -size.y / 2, size.z / 2), red, vec2(0.0f, 1.f), vec3(0)),        //1
           VertexFormat(vec3(size.x / 2, -size.y / 2, size.z / 2), red, vec2(uvinc,1.f),  vec3(0)),      //2
           VertexFormat(vec3(size.x / 2, -size.y / 2, -size.z / 2), red, vec2(uvinc,0.f), vec3(0)),       //3

           //Front?
           VertexFormat(vec3(-size.x / 2, -size.y / 2, size.z / 2), red, vec2(uvinc,0.f),   vec3(0)),     //4
           VertexFormat(vec3(-size.x / 2, size.y / 2, size.z / 2), red, vec2(uvinc, 1.f),   vec3(0)),     //5
           VertexFormat(vec3(size.x / 2, size.y / 2, size.z / 2), red, vec2(uvinc * 2,1.f), vec3(0)),        //6
           VertexFormat(vec3(size.x / 2, -size.y / 2, size.z / 2), red, vec2(uvinc * 2,0.f),vec3(0)),        //7

           //Right?
           VertexFormat(vec3(size.x / 2, -size.y / 2, size.z / 2), red, vec2(uvinc * 2,0.f),  vec3(0)),        //8
           VertexFormat(vec3(size.x / 2, size.y / 2, size.z / 2), red, vec2(uvinc * 2, 1.f),  vec3(0)),        //9
           VertexFormat(vec3(size.x / 2, size.y / 2, -size.z / 2), red, vec2(uvinc * 3,1.f),  vec3(0)),      //10
           VertexFormat(vec3(size.x / 2, -size.y / 2, -size.z / 2), red, vec2(uvinc * 3,0.f), vec3(0)),     //11

           //Top?
           VertexFormat(vec3(-size.x / 2,  size.y / 2, -size.z / 2), red, vec2(uvinc * 3,0.f),vec3(0)),      //12
           VertexFormat(vec3(-size.x / 2, size.y / 2, size.z / 2), red, vec2(uvinc * 3, 1.f), vec3(0)),       //13
           VertexFormat(vec3(size.x / 2,  size.y / 2, size.z / 2), red, vec2(uvinc * 4,1.f),  vec3(0)),        //14
           VertexFormat(vec3(size.x / 2,  size.y / 2, -size.z / 2), red, vec2(uvinc * 4,0.f), vec3(0)),       //15

           //Left?
           VertexFormat(vec3(-size.x / 2, -size.y / 2, size.z / 2), red, vec2(uvinc * 4,0.f)),     //16
           VertexFormat(vec3(-size.x / 2, size.y / 2, size.z / 2), red, vec2(uvinc * 4, 1.f)),     //17
           VertexFormat(vec3(-size.x / 2, size.y / 2, -size.z / 2), red, vec2(uvinc * 5,1.f)),     //18
           VertexFormat(vec3(-size.x / 2, -size.y / 2, -size.z / 2), red, vec2(uvinc * 5,0.f)),        //19

           //Back?
           VertexFormat(vec3(-size.x / 2, size.y / 2, -size.z / 2), red, vec2(uvinc * 6,0.f)),     //20
           VertexFormat(vec3(size.x / 2, size.y / 2, -size.z / 2), red, vec2(uvinc * 6, 1.f)),     //21
           VertexFormat(vec3(size.x / 2, -size.y / 2, -size.z / 2), red, vec2(uvinc * 5,1.f)),     //22
           VertexFormat(vec3(-size.x / 2, -size.y / 2, -size.z / 2), red, vec2(uvinc * 5,0.f)),        //23
    };

    const int n = 36;
    unsigned int indices[n] =
    {
        0,1,2,  2,3,0,
        4,5,6,  6,7,4,
        8,9,10,	 8, 10, 11,
        14,13,12,   15,14,12,
        18,17,16,   19,18,16,
        22,21,20,   23,22,20,
    };

    for (int i = 0; i < n; i += 3)
    {
        VertexFormat* f1 = &vertexAttributes[indices[i]];
        VertexFormat* f2 = &vertexAttributes[indices[i + 1]];
        VertexFormat* f3 = &vertexAttributes[indices[i + 2]];

        vec3 AB = f2->pos - f1->pos;
        vec3 AC = f3->pos - f1->pos;
        vec3 acb = AB.Cross(AC).Normalize();

        f1->Normal = f2->Normal = f3->Normal = acb.FlipNormal();
    }

    Init(vertexAttributes, vf, indices, n, GL_TRIANGLES, GL_STATIC_DRAW);
}
