#version 120

uniform sampler2D u_Texture;

varying vec4 v_Color;
varying vec2 v_UV;
varying vec3 v_Normal;

void main()
{
    vec4 color =  texture2D( u_Texture, v_UV );
    if (color.a == 0) discard;
    gl_FragColor = color;// * clamp(dot(vec3(0,0.2,-1), v_Normal), 0.0, 1.0);
}