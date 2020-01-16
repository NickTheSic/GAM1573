#pragma once

class fw::Texture;
class fw::ShaderProgram;

class Material
{
public:
	Material();
	~Material();

	void Init(fw::ShaderProgram* shader, fw::Texture* texture);

	fw::ShaderProgram* GetShader();
	fw::Texture* GetTexture();

protected:
	fw::Texture* m_Texture;
	fw::ShaderProgram* m_pShader;

};

