#version 120

uniform sampler2D u_Texture;

uniform vec3[3] u_LightColor;
uniform vec3[3] u_LightPosition;
uniform float[3] u_LightRadius;

varying vec4 v_Color;
varying vec2 v_UV;
varying vec3 v_Normal;
varying vec3 v_WorldSpacePosition;

float CalcLight(int index)
{
	vec3 normal = normalize(v_Normal);

	vec3 dirToLight = u_LightPosition[index] - v_WorldSpacePosition;
	vec3 dirToLightn = normalize(dirToLight);
	float dist = length(dirToLight);

	vec3 dtlShort = dirToLight / u_LightRadius[index];
	float atten = max(0, 1 - dot(dtlShort, dtlShort));

	float diffusedist = max(0.0, dot(dirToLightn, normal));

	diffusedist *= atten;

	return diffusedist ;
}

void main()
{
    vec4 material = texture2D( u_Texture, v_UV );
	
	float[3] light;

	for (int l = 0; l < 3; l++)
	{
		light[l] = CalcLight(l);
	}

	vec3 diffuseColor = material.rgb *( (light[0] * u_LightColor[0]) + (light[1]* u_LightColor[1]) + (light[2]* u_LightColor[2]));
	//vec3 diffuseColor = material.rgb * light[2] * u_LightColor[2];

    gl_FragColor = vec4(diffuseColor, material.a);
	//gl_FragColor = vec4(v_Normal, 1);

}