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

	vec3 dirToLight = v_LightPosition - v_WorldSpacePosition;
	dirToLight= normalize(dirToLight);

	float diffusedist = dot(dirToLight, v_Normal);
	vec3 diffuseColor = material.rgb * v_LightColor * diffusedist;

    gl_FragColor = vec4(diffuseColor, material.a);
	//gl_FragColor = vec4(v_Normal, 1);
}