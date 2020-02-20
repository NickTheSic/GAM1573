#include "GamePCH.h"

#include "Base/Mesh.h"
#include "Base/VertexFormat.h"
#include "GameObjects/Camera.h"
#include "GameObjects/GameObject.h"
#include "GameObjects/WaterPlane.h"
#include "Base/Material.h"

using namespace fw;

Mesh::Mesh()
{
    m_VBO = 0;
    m_IBO = 0;
    m_NumIndices = 0;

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

void Mesh::Init(MeshInitData* data)
{
    Init(data->Formats, data->Size, nullptr, 0, GL_TRIANGLES, GL_STATIC_DRAW);
}

void Mesh::Draw(Camera* pCamera, GameObject* pDrawObject, Material* pMaterial)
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

    SetUniformMatrix(Program, "u_WorldMatrix", *pDrawObject->GetMatrix());

    SetUniformMatrix(Program, "u_ViewMatrix", pCamera->GetViewMatrix());

    SetUniformMatrix(Program, "u_ProjectionMatrix", pCamera->GetProjectionMatrix());
    
    if (pDrawObject->GetName() == "WaterPlane")
    {
        WaterPlane* pWP = static_cast<WaterPlane*>(pDrawObject);
        SetUniform1f(Program, "u_Amplitude", pWP->GetAmplitude()); 
        SetUniform1f(Program, "u_RippleSpeed", pWP->GetRippleSpeed());
    }

    SetUniform1f(Program, "u_Time", (float)fw::GetSystemTimeSinceGameStart());

    // Setup the texture.
    int textureUnit = 0;
    glActiveTexture( GL_TEXTURE0 + textureUnit );
    glBindTexture( GL_TEXTURE_2D, pMaterial->GetTexture()->GetTextureID() );

    GLint uTexture = glGetUniformLocation( Program, "u_Texture" );
    if( uTexture != -1 )
    {
        glUniform1i( uTexture, textureUnit );
    }

    // Draw
    if( m_NumIndices == 0 )
    {
        glDrawArrays( m_PrimitiveType, 0, m_NumVerts );   
    }
    else
    {
        glDrawElements( m_PrimitiveType, m_NumIndices, GL_UNSIGNED_INT, nullptr );
    }
}

void Mesh::SetUniformMatrix(GLuint program, const char* name, const mat4& matrix)
{
    GLint uLoc = glGetUniformLocation(program, name);
    if (uLoc != -1)
    {
        glUniformMatrix4fv(uLoc, 1, false, &matrix.m11);
    }
}

void Mesh::SetUniform1f(GLuint program, const char* name, const float& num)
{
    GLuint uloc = glGetUniformLocation(program, name);
    if (uloc != -1)
    {
        glUniform1f(uloc, num);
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

	float uvinc = 1.f / 6.f; //UV Increment

    const int vf = 24;
	VertexFormat vertexAttributes[vf] =
	{
		//Bottom Face?
		VertexFormat(vec3(-size.x / 2, -size.y / 2, -size.z / 2), red, vec2(0,0.f)),      //0
		VertexFormat(vec3(-size.x / 2, -size.y / 2, size.z / 2), red, vec2(0, 1.f)),        //1
		VertexFormat(vec3(size.x / 2, -size.y / 2, size.z / 2), red, vec2(uvinc,1.f)),      //2
		VertexFormat(vec3(size.x / 2, -size.y / 2, -size.z / 2), red, vec2(uvinc,0.f)),       //3

		//Front?
		VertexFormat(vec3(-size.x / 2, -size.y / 2, size.z / 2), red, vec2(uvinc,0.f)),     //4
		VertexFormat(vec3(-size.x / 2, size.y / 2, size.z / 2), red, vec2(uvinc, 1.f)),     //5
		VertexFormat(vec3(size.x / 2, size.y / 2, size.z / 2), red, vec2(uvinc *2,1.f)),        //6
		VertexFormat(vec3(size.x / 2, -size.y / 2, size.z / 2), red, vec2(uvinc*2,0.f)),        //7

        //Right?
        VertexFormat(vec3(size.x / 2, -size.y / 2, size.z / 2), red, vec2(uvinc*2,0.f)),        //8
        VertexFormat(vec3(size.x / 2, size.y / 2, size.z / 2), red, vec2(uvinc*2, 1.f)),        //9
        VertexFormat(vec3(size.x / 2, size.y / 2, -size.z / 2), red, vec2(uvinc * 3,1.f)),      //10
        VertexFormat(vec3(size.x / 2, -size.y / 2, -size.z / 2), red, vec2(uvinc * 3,0.f)),     //11

		//Top?
        VertexFormat(vec3(-size.x / 2,  size.y / 2, -size.z / 2), red, vec2(uvinc*3,0.f)),      //12
        VertexFormat(vec3(-size.x / 2, size.y / 2, size.z / 2), red, vec2(uvinc*3, 1.f)),       //13
        VertexFormat(vec3(size.x / 2,  size.y / 2, size.z / 2), red, vec2(uvinc*4,1.f)),        //14
        VertexFormat(vec3(size.x / 2,  size.y / 2, -size.z / 2), red, vec2(uvinc*4,0.f)),       //15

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

	Init(vertexAttributes, vf, indices, n, GL_TRIANGLES, GL_STATIC_DRAW);
}

void Mesh::CreateYPlane(vec2 size, ivec2 vertcount, vec2 offset)
{

	float xStep = size.x / (vertcount.x - 1);
	float yStep = size.y / (vertcount.y - 1);

	int points = vertcount.x * vertcount.y;

	std::vector<VertexFormat> formats;


	ColorByte red(255, 0, 0, 255); //A Default color

	for (int y = 0; y < vertcount.y; y++)
	{
		for (int x = 0; x < vertcount.x ; x++)
		{
			VertexFormat vf(vec3(x * xStep + offset.x, y * yStep + offset.y, 0 ), red, vec2((x * xStep) / size.x, (y * yStep) / size.y));
			formats.push_back(vf);
		}
	}

	/*
	Indices;

	focuse on one point and box
	Lower left corner first
		//n,		n+x+1,		n+1,
		//n,		n+x,		n+x+1,
	
	*/

	std::vector<unsigned int> indices;

	float xSize = (float)vertcount.x ;

    //2 Less on the Y since we start at zero and go up,
    //It doesn't need to check past 1 less from the top row since by that point all the vertices will be made
	for (int yi = 0; yi <= (vertcount.y - 2) * vertcount.x ; yi+= xSize ) //Get the total amount of vertices, increase by the width
	{
		for (int xi = 0; xi < xSize-1; xi++)
		{
			indices.push_back(xi + yi);
            indices.push_back(xi + yi + 1);
			indices.push_back(xi + yi + xSize + 1);
								 
            indices.push_back(xi + yi);
            indices.push_back(xi + yi + xSize + 1);
			indices.push_back(xi + yi + xSize);
		}
	}


	Init(formats.data(), points, &indices[0], (int)indices.size(), GL_TRIANGLES, GL_STATIC_DRAW);

	
}

void Mesh::CreateZPlane(vec2 size, ivec2 vertcount, vec2 offset)
{

    float xStep = size.x / (vertcount.x - 1);
    float yStep = size.y / (vertcount.y - 1);

    int points = vertcount.x * vertcount.y;

    std::vector<VertexFormat> formats;

    ColorByte red(255, 0, 0, 255); //A Default color

    for (int y = 0; y < vertcount.y; y++)
    {
        for (int x = 0; x < vertcount.x; x++)
        {
            VertexFormat vf(vec3((x * xStep) - offset.x, 0, (y * yStep) - offset.y), red, vec2((x * xStep) / size.x, (y * yStep) / size.y));
            formats.push_back(vf);
        }
    }

    std::vector<unsigned int> indices;

    float xSize = (float)vertcount.x;

    //2 Less on the Y since we start at zero and go up,
    //It doesn't need to check past 1 less from the top row since by that point all the vertices will be made
    for (int yi = 0; yi <= (vertcount.y - 2) * vertcount.x; yi += xSize) //Get the total amount of vertices, increase by the width
    {
        for (int xi = 0; xi < xSize - 1; xi++)
        {
            indices.push_back(xi + yi);
            indices.push_back(xi + yi + 1);
            indices.push_back(xi + yi + xSize + 1);

            indices.push_back(xi + yi);
            indices.push_back(xi + yi + xSize + 1);
            indices.push_back(xi + yi + xSize);
        }
    }

    Init(formats.data(), points, &indices[0], (int)indices.size(), GL_TRIANGLES, GL_STATIC_DRAW);

}

void Mesh::LoadObjectFromFile(const char* objfilename)
{

    std::vector<VertexFormat> formats;
    std::vector<vec3> positions;
    std::vector<vec2> uvs;
    std::vector<vec3> normals;

    long length = 0;
    char* buffer = LoadCompleteFile(objfilename, &length);
    if (buffer == 0 || length == 0)
    {
        delete[] buffer;
        return;
    }

  
    float num;

    char* next_token = 0;
    char* line = strtok_s(buffer, "\n", &next_token);
    while (line)
    {
        if (line[0] == 'v')
        {
            if (line[1] == 'n')
            {
                vec3 norm;
                sscanf_s(line, "vn %f %f %f", &norm.x, &norm.y, &norm.z);
                normals.push_back(norm);
            }
            else if (line[1] == 't')
            {
                vec2 uv;
                sscanf_s(line, "vt %f %f", &uv.x, &uv.y);
                uvs.push_back(uv);
            }
            else
            {
                vec3 pos;
                sscanf_s(line, "v %f %f %f", &pos.x, &pos.y, &pos.z);
                positions.push_back(pos);
            }
        }
           
        else if (line[0] == 'f')
        {
            ivec3 details1;
            ivec3 details2;
            ivec3 details3;
            sscanf_s(line, "f  %d/%d/%d  %d/%d/%d  %d/%d/%d", &details1.x, &details1.y, &details1.z, &details2.x, &details2.y, &details2.z, &details3.x, &details3.y, &details3.z);

            VertexFormat vf1(positions[details1.x - 1], ColorByte(255,255,255,255), uvs[details1.y - 1]) ;
            VertexFormat vf2(positions[details2.x - 1], ColorByte(255, 255, 255, 255), uvs[details2.y - 1]);
            VertexFormat vf3(positions[details3.x - 1], ColorByte(255, 255, 255, 255), uvs[details3.y - 1]);

            formats.push_back(vf1);
            formats.push_back(vf2);
            formats.push_back(vf3);
        }

        OutputMessage("%s\n", line);
        line = strtok_s(0, "\n", &next_token);
    }

    Init(formats.data(), formats.size(), GL_TRIANGLES);

    delete[] buffer;

}

//I Wanted to ASYNC stuff.  Not going to wokr as intended
MeshInitData* Mesh::ReturnObjectInformation(const char* objfilename)
{

    std::vector<VertexFormat> formats;
    std::vector<vec3> positions;
    std::vector<vec2> uvs;
    std::vector<vec3> normals;

    long length = 0;
    char* buffer = LoadCompleteFile(objfilename, &length);
    if (buffer == 0 || length == 0)
    {
        delete[] buffer;
        return nullptr;
    }


    float num;

    char* next_token = 0;
    char* line = strtok_s(buffer, "\n", &next_token);
    while (line)
    {
        if (line[0] == 'v')
        {
            if (line[1] == 'n')
            {
                vec3 norm;
                sscanf_s(line, "vn %f %f %f", &norm.x, &norm.y, &norm.z);
                normals.push_back(norm);
            }
            else if (line[1] == 't')
            {
                vec2 uv;
                sscanf_s(line, "vt %f %f", &uv.x, &uv.y);
                uvs.push_back(uv);
            }
            else
            {
                vec3 pos;
                sscanf_s(line, "v %f %f %f", &pos.x, &pos.y, &pos.z);
                positions.push_back(pos);
            }
        }

        else if (line[0] == 'f')
        {
            ivec3 details1;
            ivec3 details2;
            ivec3 details3;
            sscanf_s(line, "f  %d/%d/%d  %d/%d/%d  %d/%d/%d", &details1.x, &details1.y, &details1.z, &details2.x, &details2.y, &details2.z, &details3.x, &details3.y, &details3.z);

            VertexFormat vf1(positions[details1.x - 1], ColorByte(255, 255, 255, 255), uvs[details1.y - 1]);
            VertexFormat vf2(positions[details2.x - 1], ColorByte(255, 255, 255, 255), uvs[details2.y - 1]);
            VertexFormat vf3(positions[details3.x - 1], ColorByte(255, 255, 255, 255), uvs[details3.y - 1]);

            formats.push_back(vf1);
            formats.push_back(vf2);
            formats.push_back(vf3);
        }

        OutputMessage("%s\n", line);
        line = strtok_s(0, "\n", &next_token);
    }

    //Init(formats.data(), formats.size(), GL_TRIANGLES);

    delete[] buffer;

    MeshInitData mid;// = new MeshInitData();
    mid.Size = formats.size();
    mid.Formats = formats.data();

    return &mid;
}
