#version 330 core

struct Material {
	vec3 ambient;
	sampler2D diffuse;
	sampler2D specular;
	float shininess;
};

#define MAX_POINT_LIGHTS 20
struct PointLight {
	vec3 position;

	//attenuation constants
	float k0;
	float k1;
	float k2;	

	vec3 ambient;
	vec3 diffuse;
	vec3 specular;

};
uniform PointLight pointLights[MAX_POINT_LIGHTS];
uniform int noPointLights;

struct DirLight{
	vec3 direction;

	vec3 ambient;
	vec3 diffuse;
	vec3 specular;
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

	vec3 ambient;
	vec3 diffuse;
	vec3 specular;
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


vec3 calcDirLight(vec3 norm, vec3 viewDir, vec3 diffMap, vec3 specMap);
vec3 calcPointLight(int idx,vec3 norm,vec3 viewDir,vec3 diffMap, vec3 specMap);
vec3 calcSpotLight(int idx,vec3 norm, vec3 viewDir, vec3 diffMap, vec3 specMap);

void main(){

	vec3 norm = normalize(Normal);
	vec3 viewDir = normalize(viewPos - FragPos);
	vec3 diffMap = vec3(texture(material.diffuse,TexCoord));
	vec3 specMap = vec3(texture(material.specular,TexCoord));

	vec3 result;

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

	FragColor = vec4(result,1.0f);

}



vec3 calcDirLight(vec3 norm, vec3 viewDir, vec3 diffMap, vec3 specMap){
	//ambient
	vec3 ambient = dirLight.ambient * diffMap;

	//diffuse
	vec3 lightDir = normalize(-dirLight.direction);
	float diff = max(dot(norm,lightDir),0.0f);
	vec3 diffuse = dirLight.diffuse * (diff * diffMap);

	//specular
	vec3 reflectDir = reflect(-lightDir,norm);
	float spec = pow(max(dot(viewDir,reflectDir),0.0f),material.shininess * 128);
	vec3 specular = dirLight.specular * (spec * specMap);

	return vec3(ambient + diffuse + specular);
}


vec3 calcPointLight(int idx,vec3 norm,vec3 viewDir,vec3 diffMap, vec3 specMap)
{
	// ambient
	vec3 ambient = pointLights[idx].ambient * diffMap;

	// diffuse
	vec3 lightDir = normalize(pointLights[idx].position - FragPos);
	float diff = max(dot(norm,lightDir),0.0f);
	vec3 diffuse = pointLights[idx].diffuse * (diff * diffMap);

	// specular
	vec3 reflectDir = reflect(-lightDir,norm);
	float spec = pow(max(dot(viewDir,reflectDir),0.0f),material.shininess * 128);
	vec3 specular = pointLights[idx].specular * (spec * specMap);

	//attenuation
	float dist = length(pointLights[idx].position - FragPos);
	float attenuation = 1.0f / (pointLights[idx].k0 + pointLights[idx].k1 * dist + pointLights[idx].k2 * (dist * dist));

	return vec3(ambient + diffuse + specular) * attenuation;
}

vec3 calcSpotLight(int idx,vec3 norm, vec3 viewDir, vec3 diffMap, vec3 specMap)
{
	vec3 lightDir = normalize(spotLights[idx].position - FragPos);
	float theta = dot(lightDir,normalize(-spotLights[idx].direction));

	//ambient
	vec3 ambient = spotLights[idx].ambient * diffMap;

	if(theta > spotLights[idx].outerCutOff) {
		//diffuse
		float diff = max(dot(norm,lightDir),0.0f);
		vec3 diffuse = spotLights[idx].diffuse * (diff * diffMap);

		//specular
		vec3 reflectDir = reflect(-lightDir,norm);
		float spec = pow(max(dot(viewDir,reflectDir),0.0f),material.shininess * 128);
		vec3 specular = spotLights[idx].specular * (spec * specMap);

		//intensity
		float intensity = (theta - spotLights[idx].outerCutOff) / (spotLights[idx].cutOff - spotLights[idx].outerCutOff);
		intensity = clamp(intensity,0.0f,1.0f);
		diffuse *= intensity;
		specular *= intensity;

		//attenuation
		float dist = length(spotLights[idx].position - FragPos);
		float attenuation = 1.0f / (spotLights[idx].k0 + spotLights[idx].k1 * dist + spotLights[idx].k2 * (dist * dist));

		return vec3(ambient + diffuse + specular) * attenuation;
	}

	else
	{
		//just render the ambietn
		return ambient;
	}
}