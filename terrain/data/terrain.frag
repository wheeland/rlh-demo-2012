#define MAX_SURFACES 8

uniform float terrainMinHeight;
uniform float terrainMaxHeight;

uniform bool showWireframe;
uniform vec4 wireframeColor;

uniform int terrainSurfaceCount;
uniform sampler2D surfaceTexture[MAX_SURFACES];
uniform float surfaceScale[MAX_SURFACES];
uniform sampler2D surfaceIntensity[MAX_SURFACES];
uniform vec2 surfaceIntensityOffset;
uniform float surfaceIntensityScale;

varying vec2 terrainPosition;
varying float terrainHeight;
varying vec3 terrainNormal;
varying vec2 positionInChunk;

void main()
{
	if (showWireframe) {
		gl_FragColor = wireframeColor;
		return;
	}
	
	// gather surface colors
	vec4 color = vec4(0.0, 0.0, 0.0, 1.0);
	float totalColor = 0.0;
	for (int i = 0; i < MAX_SURFACES; i++) {
		if (i < terrainSurfaceCount) {
			vec2 intTexCoords = surfaceIntensityOffset + positionInChunk*surfaceIntensityScale;
			
			vec4 surfaceColor = texture2D(surfaceTexture[i], terrainPosition / surfaceScale[i]);
			float surfaceIntensity = texture2D(surfaceIntensity[i], intTexCoords).r;
			
			color += surfaceColor * surfaceIntensity;
			totalColor += surfaceIntensity;
		}
	}
	if (totalColor > 0.0)
		color /= totalColor;
	color.w = 1.0;
	
	gl_FragColor = color * terrainNormal.z;
}
