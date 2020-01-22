#version 120

attribute vec2 a_Position;
attribute vec2 a_UV;

uniform mat4 u_WorldMatrix;
uniform mat4 u_ViewMatrix;
uniform mat4 u_ProjectionMatrix;

varying vec2 v_UV;

void main()
{
//Matrix * Vector

	vec2 pos = a_Position;
	
    vec4 objectSpacePosition = vec4(a_Position,0,1);
	vec4 worldPosition = u_WorldMatrix * objectSpacePosition;
    vec4 viewPos = u_ViewMatrix* worldPosition;
	vec4 clipPos = u_ProjectionMatrix * viewPos;

    //gl_Position = vec4(pos,0,1);
	gl_Position = clipPos;
    v_UV = a_UV;
}
