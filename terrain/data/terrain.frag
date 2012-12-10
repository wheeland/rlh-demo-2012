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
	// if we are in wireframe mode, just assign wireframe color and be done
	if (showWireframe) {
		gl_FragColor = wireframeColor;
		return;
	}
	
	float largestIntensity = -1.0;
	float intensities[MAX_SURFACES];
	vec2 intTexCoords = surfaceIntensityOffset + positionInChunk*surfaceIntensityScale;
	
	// find largest constributor and build final intensities, depending on the
	// impact of the single intensities
	for (int i = 0; i < MAX_SURFACES; i++) {
		if (i < terrainSurfaceCount) {
			float intensity = texture2D(surfaceIntensity[i], intTexCoords).r;
			intensities[i] = intensity;

			largestIntensity = max(largestIntensity, intensity);
		}
	}
	
	// gather surface colors
	vec4 color = vec4(0.0, 0.0, 0.0, 1.0);
	float totalColor = 0.0;
	for (int i = 0; i < MAX_SURFACES; i++) {
		if (i < terrainSurfaceCount) {
			float trueIntensity = clamp(intensities[i] - largestIntensity + 0.3, 0.0, 1.0);
			vec4 surfaceColor = texture2D(surfaceTexture[i], terrainPosition / surfaceScale[i]);
			
			color += surfaceColor * trueIntensity;
			totalColor += trueIntensity;
		}
	}
	
	if (totalColor > 0.0)
		color /= totalColor;
	
	gl_FragColor = vec4(color.rgb * (0.5 + 0.5*terrainNormal.z), 1.0);
}
