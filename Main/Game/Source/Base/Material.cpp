#include "GamePCH.h"
#include "Material.h"

Material::Material()
{

}

Material::~Material()
{

}

void Material::Init(ShaderProgram* shader, Texture* texture)
{
	m_pShader = shader;
	m_Texture = texture;
}

inline ShaderProgram* Material::GetShader()
{
	return m_pShader;
}

inline Texture* Material::GetTexture()
{
	return m_Texture;
}
