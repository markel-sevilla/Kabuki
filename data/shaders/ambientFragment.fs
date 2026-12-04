#version 430 core

layout ( location = 0) in vec2 UV;

uniform sampler2D diffuseTex;
uniform sampler2D ambientMask;
uniform float ambient;
uniform bool occlussion;

layout (location = 0) out vec4 FragColor;

void main()
 {
	 float mask = 1.0;

	 if(occlussion)
	     mask = texture(ambientMask, UV).r;
	 
     FragColor = vec4(ambient * mask * texture(diffuseTex, UV).rgb, 1);
 }