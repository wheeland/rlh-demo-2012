#version 330 compatibility

layout (location = 0) in vec3 Vertex;
layout (location = 1) in vec3 Normal;
layout (location = 2) in vec4 SurfaceIntensities;

out vec3 position;
out vec3 relativePosition;
out vec3 normal;
out vec4 surfaces;
out vec4 biomes;

uniform vec2 TerrainVertexOffset;
uniform float TerrainVertexMultiplier;
uniform float TerrainSize;

uniform float TerrainMinHeight;
uniform float TerrainMaxHeight;

uniform sampler2D BiomeIntensities[];
uniform int BiomeCount;


void main()
{
	vec2 pos = TerrainVertexOffset + Vertex.xy * TerrainVertexMultiplier;
	
	relativePosition.xy = pos / TerrainSize;
	relativePosition.z = Vertex.z;
	if (relativePosition.z > 0)
		relativePosition.z /= TerrainMaxHeight;
	else
		relativePosition.z /= -TerrainMinHeight;
	
	position.xy = pos;
	position.z = Vertex.z;
//	position.z = max(Vertex.z, 0.0);
	normal = Normal;
	surfaces = SurfaceIntensities;
	
	biomes = texture2D(BiomeIntensities[0], relativePosition.xy*0.5 + vec2(0.5, 0.5));
	
	gl_Position = gl_ModelViewProjectionMatrix * vec4(position, 1.0);
}
