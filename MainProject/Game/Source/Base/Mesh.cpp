#include "GamePCH.h"

#include "Base/Mesh.h"
#include "Base/VertexFormat.h"
#include "GameObjects/Camera.h"
#include "GameObjects/GameObject.h"
#include "Base/Material.h"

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

void Mesh::Draw(Camera* pCamera, vec3 pos, Material* pMaterial)
{
    assert( m_PrimitiveType != -1 );
    assert( m_NumVerts != 0 );

    // Setup attributes.
    glBindBuffer( GL_ARRAY_BUFFER, m_VBO );
    glBindBuffer( GL_ELEMENT_ARRAY_BUFFER, m_IBO );

	if (pMaterial->GetShader() == nullptr) return;

	GLuint Program = pMaterial->GetShader()->GetProgram();

    GLint locPosition = glGetAttribLocation(Program, "a_Position" );
    if( locPosition != -1 )
    {
        glVertexAttribPointer( locPosition, 3, GL_FLOAT, GL_FALSE, 24, (void*)0 );
        glEnableVertexAttribArray( locPosition );
    }

    GLint locColor = glGetAttribLocation( Program, "a_Color" );
    if( locColor != -1 )
    {
        glVertexAttribPointer( locColor, 4, GL_UNSIGNED_BYTE, GL_TRUE, 24, (void*)12 );
        glEnableVertexAttribArray( locColor );
    }

    GLint locUV = glGetAttribLocation( Program, "a_UV" );
    if( locUV != -1 )
    {
        glVertexAttribPointer( locUV, 2, GL_FLOAT, GL_FALSE, 24, (void*)16 );
        glEnableVertexAttribArray( locUV );
    }

    // Enable shader and setup uniforms.
    glUseProgram( Program );

    GLint uWorldMatrix = glGetUniformLocation(Program, "u_WorldMatrix" );
    if(uWorldMatrix != -1 )
    {
        mat4 mat;
        mat.CreateSRT(1,0,vec3(pos.x,pos.y,0));
        glUniformMatrix4fv(uWorldMatrix, 1, false, &mat.m11);
    }

	GLint uViewMatrix = glGetUniformLocation(Program, "u_ViewMatrix");
	if (uViewMatrix != -1)
	{
		mat4 mat;
		mat.CreateLookAtViewLeftHanded(pCamera->GetPosition(), vec3(0, 1, 0), vec3(0, 0, 0));
		glUniformMatrix4fv(uViewMatrix, 1, false, &mat.m11);
	}

    GLint uProjectionMatrix = glGetUniformLocation(Program, "u_ProjectionMatrix" );
    if(uProjectionMatrix != -1 )
    {
		mat4 proj;
		proj.CreatePerspectiveVFoV(50.0, 1.0f, 0.01f, 100.f);
		glUniformMatrix4fv(uProjectionMatrix, 1, false, &proj.m11);
    }

    // Setup the texture.
    int textureUnit = 0;
    glActiveTexture( GL_TEXTURE0 + textureUnit );
    glBindTexture( GL_TEXTURE_2D, pMaterial->GetTexture()->GetTextureID() );
    GLint uTexture = glGetUniformLocation( Program, "u_Texture" );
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

    VertexFormat vertexAttributes[] =
    {
        VertexFormat( vec2( -size.x/2, -size.y/2 ) + offset, ColorByte( 255, 255, 255, 255 ), vec2( 0.0f, 0.0f ) ),
        VertexFormat( vec2( -size.x/2,  size.y/2 ) + offset, ColorByte( 255, 255, 255, 255 ), vec2( 0.0f, 1.0f ) ),
        VertexFormat( vec2(  size.x/2,  size.y/2 ) + offset, ColorByte( 255, 255, 255, 255 ), vec2( 1.0f, 1.0f ) ),
        VertexFormat( vec2(  size.x/2, -size.y/2 ) + offset, ColorByte( 255, 255, 255, 255 ), vec2( 1.0f, 0.0f ) ),
    };

    unsigned int indices[6] = { 0,2,1, 0,3,2 };

    Init( vertexAttributes, 4, indices, 6, GL_TRIANGLES, GL_STATIC_DRAW );
}

void Mesh::CreateCube(vec3 size)
{
	ColorByte red(255, 0, 0, 255);
	//ColorByte green(0, 255, 0, 255);
	//ColorByte blue(0, 0, 255, 255);
	//ColorByte purple(180, 0, 180, 255);
	//ColorByte yellow(0, 150, 150, 255);

	float uvinc = 1.f / 6.f; //UV Increment

	VertexFormat vertexAttributes[] =
	{
		//Bottom Face?
		VertexFormat(vec3(-size.x / 2, -size.y / 2, -size.z / 2), red, vec2(0.f,0.f)),
		VertexFormat(vec3(-size.x / 2, -size.y / 2, size.z / 2), red, vec2(uvinc, 0.f)),
		VertexFormat(vec3(size.x / 2, -size.y / 2, size.z / 2), red, vec2(uvinc,1.f)),
		VertexFormat(vec3(size.x / 2, -size.y / 2, -size.z / 2), red, vec2(0.f,0.f)),

		//Front?
		VertexFormat(vec3(-size.x / 2, -size.y / 2, size.z / 2), red, vec2(uvinc,0.f)),
		VertexFormat(vec3(-size.x / 2, size.y / 2, size.z / 2), red, vec2(uvinc, 1.f)),
		VertexFormat(vec3(size.x / 2, size.y / 2, size.z / 2), red, vec2(uvinc *2,1.f)),
		VertexFormat(vec3(size.x / 2, -size.y / 2, size.z / 2), red, vec2(uvinc*2,0.f)),

		//
	};
	const int n = 12;
	unsigned int indices[n] =
	{
		0,1,2,
		0,2,3,
		4,5,6,
		4,7,6,
	};

	Init(vertexAttributes, 4, indices, n, GL_TRIANGLES, GL_STATIC_DRAW);
}

