#version 120

uniform sampler2D u_Texture;

uniform vec3 u_LightColor;
uniform vec3 u_LightPosition;

varying vec4 v_Color;
varying vec2 v_UV;
varying vec3 v_Normal;
varying vec3 v_WorldSpacePosition;

void main()
{
    vec4 material = texture2D( u_Texture, v_UV );
	//vec3 normal = mat3(transpose(inverse(v_WorldSpacePosition))) * v_Normal;// ); //Stole from internet
	vec3 normal = normalize(v_Normal);
	//normal *= normalize(v_WorldSpacePosition);
	

	vec3 dirToLight = u_LightPosition - v_WorldSpacePosition;
	float dist = length(dirToLight);

	float lightradius = 500.0f; //Uniform
	vec3 dtlShort = dirToLight / lightradius;
	float atten = max(0, 1 - dot(dtlShort, dtlShort));

	vec3 dirToLightn = normalize(dirToLight);

	float diffusedist = max(0.0, dot(dirToLightn, normal));

	diffusedist *= atten;
	//diffusedist /= clamp(0.05*dist*dist, 0 , 1 ); //0.05 is a uniform
	vec3 diffuseColor = material.rgb * u_LightColor * diffusedist;

    gl_FragColor = vec4(diffuseColor, material.a);
	//gl_FragColor = vec4(v_Normal, 1);

}