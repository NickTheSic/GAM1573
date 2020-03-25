#version 120

attribute vec3 a_Position;
attribute vec2 a_UV;
attribute vec4 a_Color;
attribute vec3 a_Normal;

uniform mat4 u_WorldMat;
uniform mat4 u_ViewMat;
uniform mat4 u_ProjMat;
uniform vec3 u_LightColor;
uniform vec3 u_LightPosition;

varying vec2 v_UV;
varying vec4 v_Color;
varying vec3 v_Normal;
varying vec3 v_LightColor;
varying vec3 v_LightPosition;

varying vec3 v_WorldSpacePosition;

void main()
{

    vec4 objectSpacePos = vec4( a_Position, 1 );
    vec4 worldSpacePos = u_WorldMat * objectSpacePos;
    vec4 viewSpacePos = u_ViewMat * worldSpacePos;
    vec4 clipSpacePos = u_ProjMat * viewSpacePos;

    gl_Position = clipSpacePos;

    //vec4 pos = vec4( a_Position, 1 );
    //pos = u_WorldMat * pos;
    //pos = u_ViewMat * pos;
    //pos = u_ProjMat * pos;
    //
    //gl_Position = pos;

    v_WorldSpacePosition = worldSpacePos.xyz;

   // vec4 worldLight = u_WorldMat * vec4(u_LightPosition,1);
   // v_LightPosition = worldLight.xyz;

    v_UV = a_UV;
	v_Color = vec4(a_Normal, 1);
    v_LightColor = u_LightColor;
    v_LightPosition = u_LightPosition;
	//v_Color = a_Color;
	v_Normal = a_Normal;
}
