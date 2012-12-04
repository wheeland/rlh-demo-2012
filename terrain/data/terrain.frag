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


uniform sampler2D texx;

void main()
{
	if (showWireframe) {
		gl_FragColor = wireframeColor;
		return;
	}
	
	vec4 color = vec4(0.0, 0.0, 0.0, 1.0);
	float relHeight = (terrainHeight - terrainMinHeight) / (terrainMaxHeight - terrainMinHeight);
	
	// gather surface colors
//	for (int i = 0; i < MAX_SURFACES; i++) {
//		if (i < terrainSurfaceCount) {
//			color += texture2D(surfaceTexture[i], terrainPosition / surfaceScale[i]);
//		}
//	}
	color = texture2D(texx, vec2(0.5,0.5));
	color.w = 1.0;
	
//	gl_FragColor = mix(vec4(0,1,0,1),vec4(1,0,0,1), relHeight);
//	gl_FragColor = vec4(1,1,1,1) * terrainNormal.z;
	gl_FragColor = color;
}
