#include "GamePCH.h"
#include "Material.h"

Material::Material()
{
	m_pShader = nullptr;
	m_Texture = nullptr;
}

Material::~Material()
{

}

void Material::Init(fw::ShaderProgram* shader, fw::Texture* texture)
{
	m_pShader = shader;
	m_Texture = texture;
}

fw::ShaderProgram* Material::GetShader()
{
	return m_pShader;
}

fw::Texture* Material::GetTexture()
{
	return m_Texture;
}
