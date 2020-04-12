#version 120

attribute vec3 a_Position;
attribute vec2 a_UV;
attribute vec3 a_Normal;

uniform mat4 u_WorldMatrix;
uniform mat4 u_ViewMatrix;
uniform mat4 u_ProjectionMatrix;

varying vec2 v_UV;
varying vec3 v_Normal;
varying vec3 v_WorldSpacePosition;

void main()
{
//Matrix * Vector

	vec3 pos = a_Position;
	
    vec4 objectSpacePosition = vec4(a_Position,1);
	vec4 worldPosition = u_WorldMatrix * objectSpacePosition;
    vec4 viewPos = u_ViewMatrix* worldPosition;
	vec4 clipPos = u_ProjectionMatrix * viewPos;

    //gl_Position = vec4(pos,0,1);
	gl_Position = clipPos;
    v_UV = a_UV;
	v_WorldSpacePosition = worldPosition.xyz;
	//v_Normal = a_Normal;
	v_Normal = (u_WorldMatrix * vec4(a_Normal, 0)).xyz;

}
