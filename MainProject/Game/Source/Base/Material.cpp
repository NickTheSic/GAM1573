#include "GamePCH.h"
#include "Material.h"

Material::Material(fw::ShaderProgram* shader, fw::Texture* texture)
{
    m_pShader = shader;
    m_Texture = texture;
}

Material::~Material()
{

}

fw::ShaderProgram* Material::GetShader()
{
	return m_pShader;
}

fw::Texture* Material::GetTexture()
{
	return m_Texture;
}
