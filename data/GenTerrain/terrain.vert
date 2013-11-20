uniform int chunkSize;
uniform bool showWireframe;

uniform float heightFactor;
uniform vec2 terrainVertexOffset;
uniform float terrainVertexMultiplier;
uniform float terrainSize;

varying vec2 terrainPosition;
varying vec2 terrainRelPosition;
varying float terrainHeight;
varying vec3 terrainNormal;

varying vec2 positionInChunk;

void main()
{
	terrainPosition = terrainVertexOffset + gl_Vertex.xy * terrainVertexMultiplier;
	terrainRelPosition = terrainPosition / terrainSize;
	terrainHeight = gl_Vertex.z * heightFactor;
	
	terrainNormal = normalize(vec3(gl_Normal.xy * heightFactor, gl_Normal.z));
	
//	if (showWireframe) {
//		float chunkDimensions = terrainVertexMultiplier * chunkSize;
//		terrainHeight += (terrainMaxHeight - terrainMinHeight) / 400000.0 * chunkDimensions;
//	}

	positionInChunk = vec2(gl_Vertex) / float(chunkSize);
	gl_Position = gl_ModelViewProjectionMatrix * vec4(terrainPosition, terrainHeight, 1.0);
}
