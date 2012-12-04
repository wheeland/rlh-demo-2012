#define MAX_SURFACES 4

uniform float terrainMinHeight;
uniform float terrainMaxHeight;

uniform bool showWireframe;
uniform vec4 wireframeColor;

varying vec2 terrainPosition;
varying float terrainHeight;
varying vec3 terrainNormal;

varying vec2 positionInChunk;

void main()
{
	if (showWireframe) {
		gl_FragColor = wireframeColor;
	} else {
		float relHeight = (terrainHeight - terrainMinHeight) / (terrainMaxHeight - terrainMinHeight);
		gl_FragColor = mix(vec4(0,1,0,1),vec4(1,0,0,1), relHeight);
		gl_FragColor = vec4(1,1,1,1) * terrainNormal.z;
	}
}
