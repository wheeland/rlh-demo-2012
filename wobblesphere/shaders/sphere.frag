#version 120

uniform vec3 ambientColor;
uniform vec3 diffuseColor;
uniform vec3 specularColor;
uniform float shininess;

uniform vec3 cameraPosition;
uniform vec3 cameraUp;

uniform float minRadius;
uniform float maxRadius;

varying vec3 normal;
varying vec3 position;
varying vec2 latLon;

void main() {
	vec3 zAxis = normalize(-cameraPosition);
	vec3 yAxis = normalize(cameraUp);
	vec3 xAxis = cross(zAxis, yAxis);
	
	vec3 lightPosition = -3*zAxis+2*xAxis;
	vec3 n = normalize(normal);
	vec3 L = normalize(lightPosition - position);
	vec3 R = normalize(2.0 * dot(L, n) * n - L);
	vec3 V = normalize(cameraPosition - position);
	
	float diff = max(0.0, dot(n, L));
	float spec = max(0.0, pow(dot(R, V), shininess));
	
	vec4 posColor = vec4(position.y+1,0,0,1) * 0.8;
	float relHeight = (length(position) - minRadius) / (maxRadius-minRadius);
	
	float hp = 3.141592 / 2.0;
	gl_FragColor = vec4(ambientColor + diff*diffuseColor + spec*specularColor, 1.0);
}
