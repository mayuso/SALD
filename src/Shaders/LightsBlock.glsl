// Lights uniform block, binding Sald::UniformBinding::Lights.
// Layout: Sald::Std140::Lights in Sald/Renderer/ShaderLayout.h.
// MAX_POINT_LIGHTS and MAX_SPOT_LIGHTS are defined by the engine.

struct Light
{
	vec3 color;
	float ambientIntensity;
	float diffuseIntensity;
};

struct DirectionalLight
{
	Light base;
	vec3 direction;
};

struct PointLight
{
	Light base;
	vec3 position;
	float constant;
	float linear;
	float exponent;
};

struct SpotLight
{
	PointLight base;
	vec3 direction;
	float edge;
};

layout(std140) uniform Lights
{
	mat4 directionalLightTransform;
	DirectionalLight directionalLight;
	PointLight pointLights[MAX_POINT_LIGHTS];
	SpotLight spotLights[MAX_SPOT_LIGHTS];
	// Per omni shadow slot (point lights first, then spot lights)
	float omniShadowFarPlanes[MAX_POINT_LIGHTS + MAX_SPOT_LIGHTS];
	// Exponential-squared distance fog; fogDensity 0 disables it
	vec3 fogColor;
	float fogDensity;
	int pointLightCount;
	int spotLightCount;
};
