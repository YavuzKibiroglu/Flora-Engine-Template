#version 330 core

struct Material {
	vec4 diffuse;
	vec4 specular;
	float shininess;
};

uniform sampler2D diffuse0;
uniform sampler2D specular0;

#define MAX_POINT_LIGHTS 20
struct PointLight {
	vec3 position;

	//attenuation constants
	float k0;
	float k1;
	float k2;	

	vec4 ambient;
	vec4 diffuse;
	vec4 specular;

};
uniform PointLight pointLights[MAX_POINT_LIGHTS];
uniform int noPointLights;

struct DirLight{
	vec3 direction;

	vec4 ambient;
	vec4 diffuse;
	vec4 specular;

	sampler2D depthBuffer;
	mat4 lightSpaceMatrix;
};
uniform DirLight dirLight;

#define MAX_SPOT_LIGHTS 5
struct SpotLight{
	vec3 position;
	vec3 direction;

	float cutOff;
	float outerCutOff;

	//attenuation constants
	float k0;
	float k1;
	float k2;

	vec4 ambient;
	vec4 diffuse;
	vec4 specular;

	float nearPlane;
	float farPlane;

	sampler2D depthBuffer;
	mat4 lightSpaceMatrix;
};
uniform SpotLight spotLights[MAX_SPOT_LIGHTS];
uniform int noSpotLights;

out vec4 FragColor;



in vec3 FragPos;
in vec3 Normal;
in vec2 TexCoord;

//uniform vec4 uniformColor;
//uniform float visiblty;

//uniform sampler2D texture1;
//uniform sampler2D texture2;

uniform Material material;
uniform PointLight light;

uniform vec3 viewPos;
uniform bool useBlinn;
uniform bool useGamma;


uniform int noTex;

vec4 calcDirLight(vec3 norm, vec3 viewDir, vec4 diffMap, vec4 specMap);
vec4 calcPointLight(int idx,vec3 norm,vec3 viewDir,vec4 diffMap, vec4 specMap);
vec4 calcSpotLight(int idx,vec3 norm, vec3 viewDir, vec4 diffMap, vec4 specMap);

void main(){

	vec3 norm = normalize(Normal);
	vec3 viewDir = normalize(viewPos - FragPos);
	
	vec4 diffMap;
	vec4 specMap;

	if(noTex == 1){
		diffMap = material.diffuse;
		specMap = material.specular;
	}
	else{
		diffMap = texture(diffuse0, TexCoord);
		specMap = texture(specular0, TexCoord);
	}

	vec4 result;

	//directional
	result = calcDirLight(norm,viewDir,diffMap,specMap);

	//point lights
	for(int i = 0; i < noPointLights;i++)
	{
		result += calcPointLight(i,norm,viewDir,diffMap,specMap);
	}

	for(int i = 0; i < noSpotLights;i++)
	{
		result += calcSpotLight(i,norm,viewDir,diffMap,specMap);
	}

	if(useGamma){
		float gamma  = 2.2f;
		result.rgb = pow(result.rgb,vec3(1.0f / gamma));
	}

	float near = 0.1f;
	float far = 100.0f;
	float z = gl_FragCoord.z * 2.0f - 1.0f;
	float linearDepth = (2.0f * near * far) / (z * (far - near) - (far + near));
	float factor = (near + linearDepth) / (near - far);

	result.rgb *= 1 - factor;


	FragColor = result;
}

float calcDirLightShadow(vec3 norm, vec3 lightDir){
	vec4 fragPosLightSpace = dirLight.lightSpaceMatrix * vec4(FragPos,1.0f);

	vec3 projCoords = fragPosLightSpace.xyz / fragPosLightSpace.w;

	projCoords = projCoords * 0.5f + 0.5f;

	if(projCoords.z > 1.0f)
	{
		return 0.0f;
	}

	float closestDepth = texture(dirLight.depthBuffer,projCoords.xy).r;

	float currentDepth = projCoords.z;

	float maxBias = 0.05f;
	float minBias = 0.005f;
	float bias = max(maxBias * (1.0 - dot(norm,lightDir)),minBias);


	float shadowSum = 0.0;
	vec2 texelSize = 1.0 / textureSize(dirLight.depthBuffer,0);
	for(int y = -1; y <= 1; y++)
	{
		for(int x = -1; x <= 1; x++)
		{
			float pcfDepth = texture(dirLight.depthBuffer,projCoords.xy + vec2(x,y) * texelSize).r;
			shadowSum += currentDepth - bias > pcfDepth ? 1.0f : 0.0f;
		}
	}

	return shadowSum / 9.0f;

}


vec4 calcDirLight(vec3 norm, vec3 viewDir, vec4 diffMap, vec4 specMap){
	//ambient
	vec4 ambient = dirLight.ambient * diffMap;

	//diffuse
	vec3 lightDir = normalize(-dirLight.direction);
	float diff = max(dot(norm,lightDir),0.0f);
	vec4 diffuse = dirLight.diffuse * (diff * diffMap);

	//specular
	vec4 specular = vec4(0.0,0.0,0.0,1.0);
	if(diff > 0)
	{
		float dotProd = 0.0f;
		if(useBlinn){
			//blinn phobng model
			vec3 halfwayDir = normalize(lightDir + viewDir);
			dotProd = dot(norm,halfwayDir);
		}
		else{
			//phong model
			vec3 reflectDir = reflect(-lightDir,norm);
			dotProd = dot(viewDir,reflectDir);
		}

		float spec = pow(max(dotProd,0.0f),material.shininess * 128);
		specular = dirLight.specular * (spec * specMap);
	}

	
	float shadow = calcDirLightShadow(norm,lightDir);

	return vec4(ambient + (1.0f - shadow) * (diffuse + specular));
}


vec4 calcPointLight(int idx,vec3 norm,vec3 viewDir,vec4 diffMap, vec4 specMap)
{
	// ambient
	vec4 ambient = pointLights[idx].ambient * diffMap;

	// diffuse
	vec3 lightDir = normalize(pointLights[idx].position - FragPos);
	float diff = max(dot(norm,lightDir),0.0f);
	vec4 diffuse = pointLights[idx].diffuse * (diff * diffMap);

	//specular
	vec4 specular = vec4(0.0,0.0,0.0,1.0);
	if(diff > 0)
	{
		float dotProd = 0.0f;
		if(useBlinn){
			//blinn phobng model
			vec3 halfwayDir = normalize(lightDir + viewDir);
			dotProd = dot(norm,halfwayDir);
		}
		else{
			//phong model
			vec3 reflectDir = reflect(-lightDir,norm);
			dotProd = dot(viewDir,reflectDir);
		}

		float spec = pow(max(dotProd,0.0f),material.shininess * 128);
		specular = dirLight.specular * (spec * specMap);
	}

	//attenuation
	float dist = length(pointLights[idx].position - FragPos);
	float attenuation = 1.0f / (pointLights[idx].k0 + pointLights[idx].k1 * dist + pointLights[idx].k2 * (dist * dist));

	return vec4(ambient + diffuse + specular) * attenuation;
}

float calcSpotLightShadow(int idx, vec3 norm, vec3 lightDir){
	vec4 fragPosLightSpace = spotLights[idx].lightSpaceMatrix * vec4(FragPos,1.0);

	vec3 projCoords = fragPosLightSpace.xyz / fragPosLightSpace.w;

	projCoords = projCoords * 0.5 + 0.5;

	if(projCoords.z > 1.0){
		return 0.0f;
	}

	float closestDepth = texture(spotLights[idx].depthBuffer, projCoords.xy).r;

	float z = closestDepth * 2.0 - 1.0;
	closestDepth = (2.0 * spotLights[idx].nearPlane * spotLights[idx].farPlane) / (spotLights[idx].farPlane + spotLights[idx].nearPlane - z * (spotLights[idx].farPlane - spotLights[idx].nearPlane));
	closestDepth /= spotLights[idx].farPlane;

	float currentDepth = projCoords.z;

	float maxBias = 0.05f;
	float minBias = 0.005f;
	float bias = max(maxBias * (1.0 - dot(norm,lightDir)),minBias);


	float shadowSum = 0.0;
	vec2 texelSize = 1.0 / textureSize(spotLights[idx].depthBuffer,0);
	for(int y = -1; y <= 1; y++)
	{
		for(int x = -1; x <= 1; x++)
		{
			float pcfDepth = texture(spotLights[idx].depthBuffer,projCoords.xy + vec2(x,y) * texelSize).r;
			shadowSum += currentDepth - bias > pcfDepth ? 1.0f : 0.0f;
		}
	}

	return shadowSum / 9.0f;
}


vec4 calcSpotLight(int idx,vec3 norm, vec3 viewDir, vec4 diffMap, vec4 specMap)
{
	vec3 lightDir = normalize(spotLights[idx].position - FragPos);
	float theta = dot(lightDir,normalize(-spotLights[idx].direction));

	//ambient
	vec4 ambient = spotLights[idx].ambient * diffMap;

	if(theta > spotLights[idx].outerCutOff) {
		//diffuse
		float diff = max(dot(norm,lightDir),0.0f);
		vec4 diffuse = spotLights[idx].diffuse * (diff * diffMap);

		//specular
		vec4 specular = vec4(0.0,0.0,0.0,1.0);
		if(diff > 0)
		{
			float dotProd = 0.0f;
			if(useBlinn){
				//blinn phobng model
				vec3 halfwayDir = normalize(lightDir + viewDir);
				dotProd = dot(norm,halfwayDir);
			}
			else{
				//phong model
				vec3 reflectDir = reflect(-lightDir,norm);
				dotProd = dot(viewDir,reflectDir);
		}

		float spec = pow(max(dotProd,0.0f),material.shininess * 128);
		specular = dirLight.specular * (spec * specMap);
	}

		//intensity
		float intensity = (theta - spotLights[idx].outerCutOff) / (spotLights[idx].cutOff - spotLights[idx].outerCutOff);
		intensity = clamp(intensity,0.0f,1.0f);
		diffuse *= intensity;
		specular *= intensity;

		//attenuation
		float dist = length(spotLights[idx].position - FragPos);
		float attenuation = 1.0f / (spotLights[idx].k0 + spotLights[idx].k1 * dist + spotLights[idx].k2 * (dist * dist));

		ambient *= attenuation;
		diffuse *= attenuation;
		specular *= attenuation;

		float shadow = calcSpotLightShadow(idx,norm,lightDir);

		return vec4(ambient + (1.0 - shadow) * (diffuse + specular));
	}

	else
	{
		//just render the ambietn
		return ambient;
	}
}