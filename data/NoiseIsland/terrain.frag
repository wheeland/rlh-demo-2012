#version 330 compatibility

#define MAX_SURFACES 8

in vec3 position;
in vec2 relativePosition;
in vec3 normal;
in vec4 surfaces;

layout (location = 0) out vec4 color;

uniform bool showWireframe;
uniform vec4 wireframeColor;

uniform float terrainMinHeight;
uniform float terrainMaxHeight;

uniform sampler2D biomeIntensities[];

float snoise2(vec2);

void main()
{
	// if we are in wireframe mode, just assign wireframe color and be done
	if (showWireframe) {
		color = wireframeColor;
		return;
	}
	
	float relHeight = position.z / terrainMaxHeight;
	
	vec3 tercolor;
	if (relHeight < 0.0)
		tercolor = mix(vec3(0.1, 0.4, 0.6), vec3(0.1, 0.15, 0.5), -relHeight*2.5);
	else if (relHeight < 0.1)
		tercolor = mix(vec3(0.9,0.9,0.5), vec3(0.3, 0.8, 0.0), relHeight/0.1);
	else if (relHeight < 0.5)
		tercolor = mix(vec3(0.3, 0.8, 0.0), vec3(0.8, 0.7, 0.3), (relHeight-0.1)/0.4);
	else
		tercolor = mix(vec3(0.8, 0.7, 0.3), vec3(1.0, 0.0, 0.0), (relHeight-0.5)/0.5);
	
	vec4 biomes = texture2D(biomeIntensities[0], relativePosition*0.5 + vec2(0.5, 0.5));
	
	tercolor = biomes * normal.z;
	
	color = vec4(tercolor,1);
}
