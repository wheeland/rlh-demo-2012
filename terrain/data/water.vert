uniform vec2 center;
uniform float waterHeight;
uniform float radius;

void main() {
	vec2 realPos = center + normalize(gl_Vertex.xy - center) * (radius/2.0);
	vec4 vertexPos = vec4(realPos, waterHeight, 1.0);
	
	gl_Position = gl_ModelViewProjectionMatrix * (vertexPos * 1000);
}
