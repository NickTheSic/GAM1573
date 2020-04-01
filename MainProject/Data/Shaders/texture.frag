#version 120

uniform sampler2D u_Texture;

varying vec4 v_Color;
varying vec2 v_UV;
varying vec3 v_Normal;

void main()
{
    //vec4 color =  texture2D( u_Texture, v_UV );// * clamp(dot(vec3(0.8,-0.8, 1), -v_Normal), 0.0, 1.);
     vec4 color =  texture2D( u_Texture, v_UV ) * clamp(dot(vec3(0.8,-0.8, 1), -v_Normal), 0.0, 1.);
    //if (color.a == 0) discard;
    gl_FragColor = vec4(color.xyz, 1) ;
}