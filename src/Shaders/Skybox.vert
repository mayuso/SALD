
layout (location = 0) in vec3 pos;

out vec3 TexCoords;

#include "CameraBlock.glsl"

void main()
{
	TexCoords = pos;
	// Rotation only: the sky stays at the same distance wherever the camera is
	gl_Position = projection * mat4(mat3(view)) * vec4(pos, 1.0);
}