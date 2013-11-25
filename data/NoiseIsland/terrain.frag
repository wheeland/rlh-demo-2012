#version 330 compatibility

#define MAX_SURFACES 8

in vec3 position;
in vec3 relativePosition;
in vec3 normal;
in vec4 surfaces;

layout (location = 0) out vec4 color;

uniform bool showWireframe;
uniform vec4 wireframeColor;

uniform float TerrainRuggedness;

uniform int SurfaceCount;
uniform int BiomeCount;
uniform sampler2D BiomeIntensities[];
uniform sampler2D BiomeSurfaces[16];

float snoise2(vec2);

#define surfaceNoiseScaling 0.05

vec3 mapToColor(float val) {
	val = clamp(4*val, 0, 4);
	if (val < 1) return mix(vec3(0,0,1), vec3(0,1,0), val);
	if (val < 2) return mix(vec3(0,1,0), vec3(1,1,0), val-1);
	if (val < 3) return mix(vec3(1,1,0), vec3(1,0,0), val-2);
	return mix(vec3(1,0,0), vec3(1,1,1), val-3);
}

int getSurface()
{
	vec4 noisedSurfaces = surfaces;
	vec2 samplePos1 = position.xy * surfaceNoiseScaling;
//	noisedSurfaces.x *= 0.9 + 0.2*snoise2(samplePos1 + vec2(10,10));
//	noisedSurfaces.y *= 0.9 + 0.2*snoise2(samplePos1 + vec2(20,10));
//	noisedSurfaces.z *= 0.9 + 0.2*snoise2(samplePos1 + vec2(10,20));
//	noisedSurfaces.w *= 0.9 + 0.2*snoise2(samplePos1 + vec2(20,20));
	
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

void addSurfaceTexture(inout vec3 col, float intensity, int texIndex, inout float total)
{
	if (intensity > 0.1) {
		intensity *= intensity;
		vec3 s1c = texture2D(BiomeSurfaces[texIndex + 0], position.xy / 5.0).rgb;
		vec3 s2c = texture2D(BiomeSurfaces[texIndex + 1], position.xy / 5.0).rgb;
		vec3 s3c = texture2D(BiomeSurfaces[texIndex + 2], position.xy / 5.0).rgb;
		vec3 s4c = texture2D(BiomeSurfaces[texIndex + 3], position.xy / 5.0).rgb;
		
		float f1 = surfaces.x * surfaces.x;
		float f2 = surfaces.y * surfaces.y;
		float f3 = surfaces.z * surfaces.z;
		float f4 = surfaces.w * surfaces.w;
		
		vec3 add = s1c*f1 + s2c*f2 + s3c*f3 + s4c*f4;
		
		col += intensity * add;
		total += intensity * (f1 + f2 + f3 + f4);
	}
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
		vec4 biomes = texture2D(BiomeIntensities[0], relativePosition.xy*0.5 + vec2(0.5, 0.5));
		addSurfaceTexture(scolor, biomes.x, 0*SurfaceCount, total);
		addSurfaceTexture(scolor, biomes.y, 1*SurfaceCount, total);
		addSurfaceTexture(scolor, biomes.z, 2*SurfaceCount, total);
		
		scolor /= total;
	
		color = vec4(scolor * normal.z, 1.0);
	}
	
	float rval = TerrainRuggedness;
	color = vec4(mapToColor(rval), 1.0);
}
