#define MAX_SURFACES 8

uniform float terrainMinHeight;
uniform float terrainMaxHeight;

uniform bool showWireframe;
uniform vec4 wireframeColor;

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
	
	float relHeight = terrainHeight / terrainMaxHeight;
	vec3 tercolor;
	if (relHeight < 0.0)
		tercolor = vec3(0.1, 0.15, 0.5);
	else if (relHeight < 0.1)
		tercolor = mix(vec3(0.9,0.9,0.5), vec3(0.3, 0.8, 0.0), relHeight/0.1);
	else if (relHeight < 0.5)
		tercolor = mix(vec3(0.3, 0.8, 0.0), vec3(0.8, 0.7, 0.3), (relHeight-0.1)/0.4);
	else
		tercolor = mix(vec3(0.8, 0.7, 0.3), vec3(1.0, 0.0, 0.0), (relHeight-0.5)/0.5);
	gl_FragColor = vec4(tercolor,1);
}
