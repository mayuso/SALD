// Camera uniform block, binding Sald::UniformBinding::Camera.
// Layout: Sald::Std140::Camera in Sald/Renderer/ShaderLayout.h
layout(std140) uniform Camera
{
	mat4 view;
	mat4 projection;
	vec3 eyePosition;
};
