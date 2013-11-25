#version 330 compatibility

#define MAX_SURFACES 8

in vec3 position;
in vec3 relativePosition;
in vec3 normal;
in vec4 surfaces;
in vec4 biomes;

layout (location = 0) out vec4 color;

uniform bool showWireframe;
uniform vec4 wireframeColor;

uniform int SurfaceCount;
uniform int BiomeCount;
uniform sampler2D BiomeSurfaces[16];

float snoise2(vec2);

#define surfaceNoiseScaling 0.05

int getSurface()
{
	vec4 noisedSurfaces = surfaces;
	vec2 samplePos1 = position.xy * surfaceNoiseScaling;
//	noisedSurfaces.x *= 1.5 + (snoise2(samplePos1 + vec2(10,10)));
//	noisedSurfaces.y *= 1.5 + (snoise2(samplePos1 + vec2(20,10)));
//	noisedSurfaces.z *= 1.5 + (snoise2(samplePos1 + vec2(10,20)));
//	noisedSurfaces.w *= 1.5 + (snoise2(samplePos1 + vec2(20,20)));
	
	int result = 0;
	float highestValue = noisedSurfaces.x;
	if (noisedSurfaces.y > highestValue) {
		result = 1; highestValue = noisedSurfaces.y;
	}
	if (noisedSurfaces.z > highestValue) {
		result = 2; highestValue = noisedSurfaces.z;
	}
	if (noisedSurfaces.w > highestValue) {
		result = 3; highestValue = noisedSurfaces.w;
	}
	
	return result;
}

void addSurfaceTexture(inout vec3 col, float intensity, sampler2D tex, inout float total)
{
	vec3 surfaceColor = texture2D(tex, position.xy / 5.0).rgb;
	col += intensity * surfaceColor;
	total += intensity;
}

void main()
{
	// if we are in wireframe mode, just assign wireframe color and be done
	if (showWireframe) {
		color = wireframeColor;
		return;
	}
	
	if (relativePosition.z < 0.0) {
		float factor = 5*(length(relativePosition.xy) - 0.2);
		color = mix(vec4(0.1, 0.4, 0.6, 1.0), vec4(0.0, 0.05, 0.25, 1.0), clamp(factor, 0.0, 1.0));
	}
	else {
		int surface = getSurface();
		
		// mix biome textures
		vec3 scolor = vec3(0.0, 0.0, 0.0);
		float total = 0.0;
		addSurfaceTexture(scolor, biomes.x, BiomeSurfaces[0*SurfaceCount + surface], total);
		
		scolor /= total;
	
		color = vec4(scolor * normal.z, 1.0);
	}
}
