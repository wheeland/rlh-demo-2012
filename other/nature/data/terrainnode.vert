#define CHUNK_SIZE 16.0

uniform vec2 chunkPosition;
uniform float coordMultiplier;

varying vec3 terrainNormal;
varying vec2 terrainPosition;
varying vec2 positionInChunk;

void main()
{
	gl_Position = gl_ModelViewProjectionMatrix * gl_Vertex;
	
	terrainNormal = gl_Normal;
	terrainPosition = chunkPosition + vec2(gl_Vertex) * coordMultiplier;
	positionInChunk = vec2(gl_Vertex) / CHUNK_SIZE;
}