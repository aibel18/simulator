#define STRINGIFY(A) #A
// vertex shader
const char *vertexShaderParticle = "#version 130\n" STRINGIFY(

uniform mat4 objectTransform;

void main()
{
	vec3 p = (objectTransform*vec4(gl_Vertex.xyz, 1.0)).xyz;

	gl_Position = gl_ModelViewProjectionMatrix * vec4(p, 1.0);

	gl_TexCoord[0] = gl_MultiTexCoord0;
	gl_TexCoord[1] = gl_Color;
}
);

// pixel shader for rendering points as shaded spheres
const char *fragmentShaderParticle = STRINGIFY(

uniform sampler2D tex;
uniform vec4 color;

void main()
{
	gl_FragColor = vec4(texture2D(tex, gl_TexCoord[0].xy).xyz, 1.0f)*gl_TexCoord[1];
});
