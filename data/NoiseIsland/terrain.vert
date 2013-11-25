#version 330 compatibility

layout (location = 0) in vec3 Vertex;
layout (location = 1) in vec3 Normal;
layout (location = 2) in vec4 SurfaceIntensities;

out vec3 position;
out vec3 relativePosition;
out vec3 normal;
out vec4 surfaces;
out vec4 biomes;

uniform vec2 terrainVertexOffset;
uniform float terrainVertexMultiplier;
uniform float terrainSize;

uniform float terrainMinHeight;
uniform float terrainMaxHeight;

uniform sampler2D biomeIntensities[];


void main()
{
	vec2 pos = terrainVertexOffset + Vertex.xy * terrainVertexMultiplier;
	
	relativePosition.xy = pos / terrainSize;
	relativePosition.z = Vertex.z;
	if (relativePosition.z > 0)
		relativePosition.z /= terrainMaxHeight;
	else
		relativePosition.z /= -terrainMinHeight;
	
	position.xy = pos;
	position.z = Vertex.z;
//	position.z = max(Vertex.z, 0.0);
	normal = Normal;
	surfaces = SurfaceIntensities;
	
	biomes = texture2D(biomeIntensities[0], relativePosition.xy*0.5 + vec2(0.5, 0.5));
	
	gl_Position = gl_ModelViewProjectionMatrix * vec4(position, 1.0);
}
