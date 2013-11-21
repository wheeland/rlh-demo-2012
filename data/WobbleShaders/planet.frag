#version 120

uniform vec3 ambientColor;
uniform vec3 diffuseColor;
uniform vec3 specularColor;
uniform float shininess;

uniform vec3 cameraPosition;
uniform vec3 cameraUp;

varying vec3 position;

#define OCEAN vec3(0.0, 0.05, 0.4)
#define SHALLOW vec3(0.0, 0.3, 0.6)
#define BEACH vec3(0.8, 0.6, 0.45)
#define GRASS vec3(0.15, 0.45, 0.0)
#define WOODS vec3(0.15, 0.35, 0.12)
#define ROCK vec3(0.4, 0.4, 0.4)
#define SNOW vec3(0.9, 0.9, 0.9)

vec3 color;

void check(float val, float th1, float th2, vec3 c1, vec3 c2) {
	if (val >= th1 && val < th2) {
		float rel = (val - th1) / (th2 - th1);
		color = mix(c1, c2, rel);
	}
}

void main() {
	float rh = (length(position) - 1.0) * 10000.0;
	rh -= 40;
	
	color = OCEAN;
	check(rh, -35, 0, OCEAN, SHALLOW);
	check(rh, 0, 20, BEACH, BEACH);
	check(rh, 20, 30, BEACH, GRASS);
	check(rh, 30, 60, GRASS, GRASS);
	check(rh, 60, 90, GRASS, WOODS);
	check(rh, 90, 110, WOODS, WOODS);
	check(rh, 110, 120, WOODS, ROCK);
	check(rh, 120, 135, ROCK, ROCK);
	check(rh, 135, 2000, SNOW, SNOW);
	
	gl_FragColor = vec4(color, 1.0);
}
