#version 120

attribute vec3 a_Position;
attribute vec2 a_UV;

uniform mat4 u_WorldMatrix;
uniform mat4 u_ViewMatrix;
uniform mat4 u_ProjectionMatrix;

uniform float u_Time;
uniform float u_Amplitude;
uniform float u_RippleSpeed;

uniform vec3 u_RipplePositions[5];
uniform float u_HitTime[5];
uniform float u_RippleRadius;

varying vec2 v_UV;
varying float v_WaveHeight;


void main()
{
	vec3 pos = a_Position;

	// Get distance from the ripple position and this position
	// do something with distance to get the hieght of the point
	// add to world position y

	float yRipple = 0;

	vec3 ripple[3];
	ripple[0] = vec3(-1,0,-5);
	ripple[1] = vec3(11,0,5);
	ripple[2] = vec3 (17,0,19);

    vec4 objectSpacePosition = vec4(a_Position,1);
	vec4 worldPosition = u_WorldMatrix * objectSpacePosition;

		for (int rip = 0; rip < 3; rip++)
	{

		float z = ripple[rip].z - pos.z;
		float x = ripple[rip].x - pos.x;
		float radius =9;

		//Close it is the smaller the distance

		if ( (z*z) + (x*x) < radius * radius)
		{
			float dZ = z*z;
			float dX = x*x;
			float dist = (radius * radius) - (dZ + dX);
			//dist = sqrt(dist);

			//worldPosition.y += 1.f/(dist + 1.f) * sin( (8 * u_Time) + (dist * 1.6f) ) * u_Amplitude ;
			worldPosition.y += sin(sqrt(dist) / sqrt(dist)) * sin( u_RippleSpeed*u_Time + sqrt(dist)) * u_Amplitude;
		}
	}

	//worldPosition.y -= cos(u_Time + a_Position.x) * 0.5;// u_Amplitude;

	//worldPosition.y += cos(u_Time + pos.z);

    vec4 viewPos = u_ViewMatrix* worldPosition;
	vec4 clipPos = u_ProjectionMatrix * viewPos;

	gl_Position = clipPos;
    v_UV = a_UV;

	v_WaveHeight = worldPosition.y;
}