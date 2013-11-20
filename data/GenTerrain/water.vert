uniform vec2 center;
uniform float waterHeight;
uniform float radius;

varying vec2 position;

void main() {
	position = center + normalize(gl_Vertex.xy - center) * (radius/2.0);
	vec4 vertexPos = vec4(position, waterHeight, 1.0);
	
	gl_Position = gl_ModelViewProjectionMatrix * (vertexPos * 1000.0);
}
