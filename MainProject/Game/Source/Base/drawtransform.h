#pragma once

class drawtransform
{
public:
	virtual mat4 GetMartix() { mat4 m; m.SetIdentity(); return m; };
	virtual std::string GetName() { return "NULL drawtransform"; };
};