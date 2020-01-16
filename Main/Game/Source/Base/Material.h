#pragma once

class Texture;
class ShaderProgram;

class Material
{
public:
	Material();
	~Material();

	void Init(ShaderProgram* shader, Texture* texture);

	inline ShaderProgram* GetShader();
	inline Texture* GetTexture();

protected:
	Texture* m_Texture;
	ShaderProgram* m_pShader;

};

