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
    //vec4 color =  texture2D( u_Texture, v_UV );// * clamp(dot(vec3(0.8,-0.8, 1), -v_Normal), 0.0, 1.);
   // vec4 color =  texture2D( u_Texture, v_UV ) * clamp(dot(vec3(0.8,-0.8, 1), -v_Normal), 0.0, 1.);
    //if (color.a == 0) discard;
    //gl_FragColor = vec4(color.xyz, 1) ;
	///OLD CODE ABOVE

    vec4 material = texture2D( u_Texture, v_UV );
	vec3 normal = normalize(v_Normal);

	vec3 dirToLight = u_LightPosition - v_WorldSpacePosition;
	float dist = length(dirToLight);

	float lightradius = 500.0f; //Uniform
	vec3 dtlShort = dirToLight / lightradius;
	float atten = max(0, 1 - dot(dtlShort, dtlShort));

	vec3 dirToLightn = normalize(dirToLight);

	float diffusedist = dot(dirToLightn, normal);

	diffusedist *= atten;
	//diffusedist /= clamp(0.05*dist*dist, 0 , 1 ); //0.05 is a uniform
	vec3 diffuseColor = material.rgb * u_LightColor * diffusedist;

    gl_FragColor = vec4(diffuseColor, material.a);
	//gl_FragColor = vec4(v_Normal, 1);

}