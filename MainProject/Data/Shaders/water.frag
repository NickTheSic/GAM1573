#version 120

uniform sampler2D u_Texture;

varying vec4 v_Color;
varying vec2 v_UV;
varying float v_WaveHeight;

void main()
{
	//gl_FragColor = vec4(1-v_WaveHeight,v_WaveHeight,0,1);
	texture2D (u_Texture, v_UV);

    gl_FragColor = texture2D( u_Texture, v_UV ) + (texture2D( u_Texture, v_UV ) * vec4(v_WaveHeight,0,0,0.5));
}