#version 330 compatibility

layout (location = 0) in vec3 Vertex;
layout (location = 1) in vec3 Normal;
layout (location = 2) in vec4 SurfaceIntensities;

out vec3 position;
out vec2 relativePosition;
out vec3 normal;
out vec4 surfaces;

uniform int chunkSize;
uniform bool showWireframe;

uniform vec2 terrainVertexOffset;
uniform float terrainVertexMultiplier;
uniform float terrainSize;

void main()
{
	position.xy = terrainVertexOffset + Vertex.xy * terrainVertexMultiplier;
	position.z = Vertex.z;
	normal = Normal;
	surfaces = SurfaceIntensities;
	
	relativePosition = position.xy / terrainSize;
	
//	if (showWireframe) {
//		float chunkDimensions = terrainVertexMultiplier * chunkSize;
//		terrainHeight += (terrainMaxHeight - terrainMinHeight) / 400000.0 * chunkDimensions;
//	}
	
	gl_Position = gl_ModelViewProjectionMatrix * vec4(position, 1.0);
}
