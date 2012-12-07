uniform int chunkSize;
uniform bool showWireframe;

uniform float terrainMinHeight;
uniform float terrainMaxHeight;

uniform vec2 terrainVertexOffset;
uniform float terrainVertexMultiplier;

varying vec2 terrainPosition;
varying float terrainHeight;
varying vec3 terrainNormal;

varying vec2 positionInChunk;

void main()
{
	terrainPosition = terrainVertexOffset + gl_Vertex.xy * terrainVertexMultiplier;
	terrainHeight = gl_Vertex.z;
	
//	if (showWireframe) {
//		float chunkDimensions = terrainVertexMultiplier * chunkSize;
//		terrainHeight += (terrainMaxHeight - terrainMinHeight) / 400000.0 * chunkDimensions;
//	}

	gl_Position = gl_ModelViewProjectionMatrix * vec4(terrainPosition, terrainHeight, 1.0);
	
	terrainNormal = gl_Normal;
	positionInChunk = vec2(gl_Vertex) / chunkSize;
}
