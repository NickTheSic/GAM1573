#version 120

uniform sampler2D u_Texture;

varying vec4 v_Color;
varying vec2 v_UV;
varying vec3 v_Normal;
varying vec3 v_LightColor;
varying vec3 v_LightPosition;

varying vec3 v_WorldSpacePosition;

void main()
{
	vec4 material = texture2D( u_Texture, v_UV );
	vec3 normal = normalize(v_Normal);

	vec3 dirToLight = v_LightPosition - v_WorldSpacePosition;
	float dist = length(dirToLight);

	float lightradius = 5.0f; //Uniform
	vec3 dtlShort = dirToLight / lightradius;
	float atten = max(0, 1 - dot(dtlShort, dtlShort));

	vec3 dirToLightn = normalize(dirToLight);

	float diffusedist = dot(dirToLightn, normal);

	diffusedist *= atten;
	//diffusedist /= clamp(0.05*dist*dist, 0 , 1 ); //0.05 is a uniform
	vec3 diffuseColor = material.rgb * v_LightColor * diffusedist;

    gl_FragColor = vec4(diffuseColor, material.a);
	//gl_FragColor = vec4(v_Normal, 1);
}