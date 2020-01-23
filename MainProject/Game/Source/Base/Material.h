#pragma once

class fw::Texture;
class fw::ShaderProgram;

class Material
{
public:
	Material(fw::ShaderProgram* shader, fw::Texture* texture);
	~Material();

	fw::ShaderProgram* GetShader();
	fw::Texture* GetTexture();

protected:
	fw::Texture* m_Texture;
	fw::ShaderProgram* m_pShader;

};

