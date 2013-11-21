#define MAX_SURFACES 8

uniform float terrainMinHeight;
uniform float terrainMaxHeight;

uniform bool showWireframe;
uniform vec4 wireframeColor;

uniform sampler2D noiseTexture;
uniform sampler2D precipitationMap;

uniform int terrainSurfaceCount;
uniform sampler2D surfaceTexture[MAX_SURFACES];
uniform float surfaceScale[MAX_SURFACES];
uniform sampler2D surfaceIntensity[MAX_SURFACES];
uniform vec2 surfaceIntensityOffset;
uniform float surfaceIntensityScale;

varying vec2 terrainPosition;
varying vec2 terrainRelPosition;
varying vec3 terrainNormal;
varying vec2 positionInChunk;
varying float terrainHeight;


void main()
{
	// if we are in wireframe mode, just assign wireframe color and be done
	if (showWireframe) {
		gl_FragColor = wireframeColor;
		return;
	}
	
	int largestIntensity = 0;
	int secLargestIntensity = 0;
	float intensities[MAX_SURFACES];
	vec2 intTexCoords = surfaceIntensityOffset + positionInChunk*surfaceIntensityScale;
	
	// find largest constributor and build final intensities, depending on the
	// impact of the single intensities
	for (int i = 0; i < MAX_SURFACES; i++) {
		if (i < terrainSurfaceCount) {
			float intensity = texture2D(surfaceIntensity[i], intTexCoords).r;
			
			if (intensity > intensities[largestIntensity]) {
				secLargestIntensity = largestIntensity;
				largestIntensity = i;
			}
			
			intensities[i] = intensity;
		}
	}
	
	int choice = largestIntensity;
	float intFac = intensities[secLargestIntensity] / intensities[largestIntensity];
	float randfac = 0.9 * texture2D(noiseTexture, (terrainPosition/128.0)).r;
	intFac += clamp(4.0*intFac - 3.0, 0.0, 0.8) * texture2D(noiseTexture, (terrainPosition/128.0)).r;
	if (intFac > 1.0)
		choice = secLargestIntensity;
	
	// gather surface colors
	vec4 color = vec4(0.0, 0.0, 0.0, 1.0);
	
	for (int i = 0; i < MAX_SURFACES; i++) {
		if (i < terrainSurfaceCount) {
			if (i == choice)
				color = texture2D(surfaceTexture[i], terrainPosition / surfaceScale[i]);
//			float trueIntensity = clamp(intensities[i] - intensities[choice] + 0.3, 0.0, 1.0);
//			vec4 surfaceColor = texture2D(surfaceTexture[i], terrainPosition / surfaceScale[i]);
//			
////			if (surfaceColor.r == surfaceColor.b) {
////				float val = surfaceColor.r;
////				if (val > 0.01 && val < 0.99) {
////					val += 0.9*cnoise(vec4(terrainPosition / surfaceScale[i] / 2, i, 0));
////					if (val > 0.5)
////						val = 1.0;
////					else
////						val = 0.0;
////					val = clamp(val, 0.0, 1.0);
////					surfaceColor = vec4(val,val,val,1.0);
////				}
////			}
//			
//			color += surfaceColor * trueIntensity;
//			totalColor += trueIntensity;
		}
	}
	
//	if (totalColor > 0.0)
//		color /= totalColor;

	float illumination = (0.5 + 0.5*terrainNormal.z);
	float prec = texture2D(precipitationMap, terrainRelPosition).r;
	

	if (terrainHeight < 0.0)
		gl_FragColor = vec4(0.1, 0.15, 0.5, 1.0);
	else	
		gl_FragColor = vec4(color.rgb * illumination, 1.0);
//	gl_FragColor = vec4(mix(vec3(1,0,0), vec3(0,1,0), prec) * illumination, 1.0);

	
}
