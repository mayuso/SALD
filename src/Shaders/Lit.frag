
in vec2 TexCoord;
in vec3 Normal;
in vec3 FragPos;
in vec4 DirectionalLightSpacePos;

out vec4 color;

#include "CameraBlock.glsl"
#include "LightsBlock.glsl"

struct Material
{
	float specularIntensity;
	float shininess;
};

// Texture units are set by the engine (Sald::TextureUnit)
uniform sampler2D theTexture;
uniform sampler2D directionalShadowMap;
// Samplers cannot live in a uniform block; the far planes are in Lights
#define MAX_OMNI_SHADOWS (MAX_POINT_LIGHTS + MAX_SPOT_LIGHTS)
uniform samplerCube omniShadowMaps[MAX_OMNI_SHADOWS];

uniform Material material;

#if MAX_OMNI_SHADOWS > 8
#error SampleOmniShadow handles at most 8 omni shadow maps
#endif

// GLSL 3.30 only allows constant sampler array indices, hence the switch
float SampleOmniShadow(int index, vec3 direction)
{
	switch (index)
	{
	case 1:
#if MAX_OMNI_SHADOWS > 1
		return texture(omniShadowMaps[1], direction).r;
#endif
	case 2:
#if MAX_OMNI_SHADOWS > 2
		return texture(omniShadowMaps[2], direction).r;
#endif
	case 3:
#if MAX_OMNI_SHADOWS > 3
		return texture(omniShadowMaps[3], direction).r;
#endif
	case 4:
#if MAX_OMNI_SHADOWS > 4
		return texture(omniShadowMaps[4], direction).r;
#endif
	case 5:
#if MAX_OMNI_SHADOWS > 5
		return texture(omniShadowMaps[5], direction).r;
#endif
	case 6:
#if MAX_OMNI_SHADOWS > 6
		return texture(omniShadowMaps[6], direction).r;
#endif
	case 7:
#if MAX_OMNI_SHADOWS > 7
		return texture(omniShadowMaps[7], direction).r;
#endif
	default:
		return texture(omniShadowMaps[0], direction).r;
	}
}

vec3 sampleOffsetDirections[20] = vec3[]
(
   vec3( 1,  1,  1), vec3( 1, -1,  1), vec3(-1, -1,  1), vec3(-1,  1,  1),
   vec3( 1,  1, -1), vec3( 1, -1, -1), vec3(-1, -1, -1), vec3(-1,  1, -1),
   vec3( 1,  1,  0), vec3( 1, -1,  0), vec3(-1, -1,  0), vec3(-1,  1,  0),
   vec3( 1,  0,  1), vec3(-1,  0,  1), vec3( 1,  0, -1), vec3(-1,  0, -1),
   vec3( 0,  1,  1), vec3( 0, -1,  1), vec3( 0, -1, -1), vec3( 0,  1, -1)
);

float CalcDirectionalShadowFactor(DirectionalLight light)
{
	vec3 projCoords = DirectionalLightSpacePos.xyz / DirectionalLightSpacePos.w;
	projCoords = (projCoords * 0.5) + 0.5;

	float current = projCoords.z;

	vec3 normal = normalize(Normal);
	vec3 lightDir = normalize(directionalLight.direction);

	float bias = max(0.05 * (1.0 - dot(normal, -lightDir)), 0.0005);


	float shadow = 0.0;
	vec2 texelSize = 1.0 / textureSize(directionalShadowMap, 0);
	for(int x = -1; x <= 1; ++x)
	{
		for(int y = -1; y <= 1; ++y)
		{
			float pcfDepth = texture(directionalShadowMap, projCoords.xy + vec2(x,y) * texelSize).r;
			shadow += current - bias > pcfDepth ? 1.0 : 0.0;
		}
	}

	shadow /= 9.0;

	if(projCoords.z > 1.0)
	{
		shadow = 0.0;
	}

	return shadow;
}

float CalcOmniShadowFactor(PointLight light, int shadowIndex)
{
	vec3 fragToLight = FragPos - light.position;
	float currentDepth = length(fragToLight);

	float shadow = 0.0;
	float bias = 0.05;
	int samples = 20;

	float viewDistance = length(eyePosition - FragPos);
	float diskRadius = (1.0 + (viewDistance/omniShadowFarPlanes[shadowIndex])) / 25.0;

	for(int i = 0; i < samples; i++)
	{
		float closestDepth = SampleOmniShadow(shadowIndex, fragToLight + sampleOffsetDirections[i] * diskRadius);
		closestDepth *= omniShadowFarPlanes[shadowIndex];
		if(currentDepth -  bias > closestDepth)
		{
			shadow += 1.0;
		}
	}


	shadow /= float(samples);
	return shadow;
}

vec4 CalcLightByDirection(Light light, vec3 direction, float shadowFactor)
{
	vec4 ambientColor = vec4(light.color, 1.0f) * light.ambientIntensity;

	// direction points from the light towards the fragment; normals point outwards
	float diffuseFactor = max(dot(normalize(Normal), normalize(-direction)), 0.0f);
	vec4 diffuseColor = vec4(light.color * light.diffuseIntensity * diffuseFactor, 1.0f);

	vec4 specularColor = vec4(0, 0, 0, 0);

	if(diffuseFactor > 0.0f)
	{
		vec3 fragToEye = normalize(eyePosition - FragPos);
		vec3 reflectedVertex = normalize(reflect(direction, normalize(Normal)));

		float specularFactor = dot(fragToEye, reflectedVertex);
		if(specularFactor > 0.0f)
		{
			specularFactor = pow(specularFactor, material.shininess);
			specularColor = vec4(light.color * material.specularIntensity * specularFactor, 1.0f);
		}
	}

	return (ambientColor + (1.0 - shadowFactor) * (diffuseColor + specularColor));
}

vec4 CalcDirectionalLight()
{
	float shadowFactor = CalcDirectionalShadowFactor(directionalLight);
	return CalcLightByDirection(directionalLight.base, directionalLight.direction, shadowFactor);
}

vec4 CalcPointLight(PointLight pLight, int shadowIndex)
{
	vec3 direction = FragPos - pLight.position;
	float distance = length(direction);
	direction = normalize(direction);

	float shadowFactor = CalcOmniShadowFactor(pLight, shadowIndex);

	vec4 color = CalcLightByDirection(pLight.base, direction, shadowFactor);
	float attenuation = pLight.exponent * distance * distance +
						pLight.linear * distance +
						pLight.constant;

	return (color / attenuation);
}

vec4 CalcSpotLight(SpotLight sLight, int shadowIndex)
{
	vec3 rayDirection = normalize(FragPos - sLight.base.position);
	float slFactor = dot(rayDirection, sLight.direction);

	if(slFactor > sLight.edge)
	{
		vec4 color = CalcPointLight(sLight.base, shadowIndex);

		return color * (1.0f - (1.0f - slFactor)*(1.0f/(1.0f - sLight.edge)));

	} else {
		return vec4(0, 0, 0, 0);
	}
}

vec4 CalcPointLights()
{
	vec4 totalColor = vec4(0, 0, 0, 0);
	for(int i = 0; i < pointLightCount; i++)
	{
		totalColor += CalcPointLight(pointLights[i], i);
	}

	return totalColor;
}

vec4 CalcSpotLights()
{
	vec4 totalColor = vec4(0, 0, 0, 0);
	for(int i = 0; i < spotLightCount; i++)
	{
		totalColor += CalcSpotLight(spotLights[i], i + pointLightCount);
	}

	return totalColor;
}

void main()
{
	vec4 finalColor = CalcDirectionalLight();
	finalColor += CalcPointLights();
	finalColor += CalcSpotLights();

	vec4 litColor = texture(theTexture, TexCoord) * finalColor;

	float fogDistance = length(eyePosition - FragPos) * fogDensity;
	float visibility = exp(-fogDistance * fogDistance);
	color = vec4(mix(fogColor, litColor.rgb, visibility), litColor.a);
}