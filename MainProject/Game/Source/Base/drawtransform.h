#pragma once

class drawtransform
{
public:
	virtual mat4 GetMartix() = 0;
	virtual std::string GetName() = 0;
};