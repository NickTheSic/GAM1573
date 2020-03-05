#version 120

uniform sampler2D u_Texture;

varying vec4 v_Color;
varying vec2 v_UV;

void main()
{
	vec4 col = texture2D( u_Texture, v_UV );

	if (col.a == 0)
		discard;

	int x = int(gl_FragCoord.x);
	int y = int(gl_FragCoord.y);

	if ( mod(x+y, 4) == 0)
		discard;

    gl_FragColor = col;
}