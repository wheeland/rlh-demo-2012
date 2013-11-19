#define MAX_SURFACES 4

uniform int surfaceCount;
uniform float surfaceScalings[MAX_SURFACES];

uniform sampler2D surfaceTextures[MAX_SURFACES];
uniform sampler2D surfaceIntensities[MAX_SURFACES];

uniform float intensityScale;
uniform vec2 intensityOffset;

varying vec3 terrainNormal;
varying vec2 terrainPosition;
varying vec2 positionInChunk;


uniform sampler2D testTex;

void main()
{
	float steep = dot(terrainNormal, vec3(0,0,1));
	vec4 color = vec4(0,0,0,0);
	vec2 intensityST = (positionInChunk * intensityScale) + intensityOffset;
	
	float largestIntensity = -1.0;
	float intensities[MAX_SURFACES];
	
	// find largest constributor and build final intensities, depending on the
	// impact of the single intensities
	for (int i = 0; i < MAX_SURFACES; i++) {
		if (i < surfaceCount) {
			float intensity = texture2D(surfaceIntensities[i], intensityST).r;
			intensities[i] = intensity;
			
			if (intensity > largestIntensity) {
				largestIntensity = intensity;
			}
		}
	}
	
	// add up color
	float total = 0.0;
	for (int i = 0; i < MAX_SURFACES; i++) {
		if (i < surfaceCount) {
			float fac = intensities[i] - largestIntensity + 0.3;
			
			if (fac > 0.0) {
				vec4 sColor = texture2D(surfaceTextures[i], terrainPosition / surfaceScalings[i]);
				
				color += sColor * fac;
				total += fac;
			}
		}
	}
	
	// normalize color
	color *= (steep / total);
	color.a = 1.0;
	
	gl_FragColor = color;
}