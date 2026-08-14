

struct Material {
	vec4 diffuse;
	vec4 specular;
	float shininess;
};

uniform Material material;

uniform sampler2D diffuse0;
uniform sampler2D specular0;
uniform sampler2D normal0;

uniform sampler2D dirLightBuffer;
uniform samplerCube pointLightBuffers[MAX_POINT_LIGHTS];
uniform sampler2D spotLightBuffers[MAX_SPOT_LIGHTS];

out vec4 FragColor;



in VS_OUT{
	vec3 FragPos;
	vec2 TexCoord;

	TangentLights tanLights;
} fs_in;

uniform PointLight light;


uniform bool noTex;
uniform bool noNormalMap;

vec4 calcDirLight(vec3 norm,vec3 viewVec, vec3 viewDir, vec4 diffMap, vec4 specMap);
vec4 calcPointLight(int idx,vec3 norm,vec3 viewVec,vec3 viewDir,vec4 diffMap, vec4 specMap);
vec4 calcSpotLight(int idx,vec3 norm,vec3 viewVec, vec3 viewDir, vec4 diffMap, vec4 specMap);


#define NUM_SAMPLES 20
#define NUM_SAMPLESF 20.0f
vec3 sampleOffsetDirections[20] = vec3[]
(
   vec3(1, 1,  1), vec3( 1, -1,  1), vec3(-1, -1,  1), vec3(-1, 1,  1), 
   vec3(1, 1, -1), vec3( 1, -1, -1), vec3(-1, -1, -1), vec3(-1, 1, -1),
   vec3(1, 1,  0), vec3( 1, -1,  0), vec3(-1, -1,  0), vec3(-1, 1,  0),
   vec3(1, 0,  1), vec3(-1,  0,  1), vec3( 1,  0, -1), vec3(-1, 0, -1),
   vec3(0, 1,  1), vec3( 0, -1,  1), vec3( 0, -1, -1), vec3( 0, 0, 0)
);


void main(){

	vec3 norm = normalize(fs_in.tanLights.Normal);

	if(!noNormalMap)
	{
		norm = texture(normal0,fs_in.TexCoord).rgb;
		norm = normalize(norm * 2.0f - 1.0f);
	}

	vec3 viewVec = fs_in.tanLights.viewPos - fs_in.tanLights.FragPos;
	vec3 viewDir = normalize(viewVec);
	
	vec4 diffMap;
	vec4 specMap;

	if(noTex){
		diffMap = material.diffuse;
		specMap = material.specular;
	}
	else{
		diffMap = texture(diffuse0, fs_in.TexCoord);
		specMap = texture(specular0, fs_in.TexCoord);
	}

	vec4 result;

	//directional
	//result += calcDirLight(norm,viewVec,viewDir,diffMap,specMap);

	//point lights
	for(int i = 0; i < noPointLights;i++)
	{
		result += calcPointLight(i,norm,viewVec,viewDir,diffMap,specMap);
	}

	for(int i = 0; i < noSpotLights;i++)
	{
		result += calcSpotLight(i,norm,viewVec,viewDir,diffMap,specMap);
	}

	float gamma  = 2.2f;
	result.rgb = pow(result.rgb,vec3(1.0f / gamma));

	float near = 0.1f;
	float far = 100.0f;
	float z = gl_FragCoord.z * 2.0f - 1.0f;
	float linearDepth = (2.0f * near * far) / (z * (far - near) - (far + near));
	float factor = (near + linearDepth) / (near - far);

	result.rgb *= 1 - factor;


	FragColor = result;
}

float calcDirLightShadow(vec3 norm,vec3 viewVec, vec3 lightDir){
	vec4 fragPosLightSpace = dirLight.lightSpaceMatrix * vec4(fs_in.FragPos,1.0f);

	vec3 projCoords = fragPosLightSpace.xyz / fragPosLightSpace.w;

	projCoords = projCoords * 0.5f + 0.5f;

	if(projCoords.z > 1.0f)
	{
		return 0.0f;
	}

	float currentDepth = projCoords.z;

	float maxBias = 0.05f;
	float minBias = 0.005f;
	float bias = max(maxBias * (1.0 - dot(norm,lightDir)),minBias);


	float shadowSum = 0.0;
	vec2 texelSize = 1.0 / textureSize(dirLightBuffer,0);
	float viewDist = length(viewVec);
	float diskRadius = (1.0f + (viewDist / dirLight.farPlane)) / 30.0f;
	for(int y = -1; y <= 1; y++)
	{
		for(int x = -1; x <= 1; x++)
		{
			float pcfDepth = texture(dirLightBuffer,projCoords.xy + vec2(x,y) * texelSize * diskRadius).r;
			shadowSum += currentDepth - bias > pcfDepth ? 1.0f : 0.0f;
		}
	}

	return shadowSum / 9.0f;

}


vec4 calcDirLight(vec3 norm,vec3 viewVec, vec3 viewDir, vec4 diffMap, vec4 specMap){
	//ambient
	vec4 ambient = dirLight.ambient * diffMap;

	//diffuse
	vec3 lightDir = normalize(-fs_in.tanLights.dirLightDirection);
	float diff = max(dot(norm,lightDir),0.0f);
	vec4 diffuse = dirLight.diffuse * (diff * diffMap);

	//specular
	vec4 specular = vec4(0.0,0.0,0.0,1.0);
	if(diff > 0)
	{
		float dotProd = 0.0f;
		//blinn phobng model
		vec3 halfwayDir = normalize(lightDir + viewDir);
		dotProd = dot(norm,halfwayDir);
		
		

		float spec = pow(max(dotProd,0.0f),material.shininess * 128);
		specular = dirLight.specular * (spec * specMap);
	}

	
	//float shadow = calcDirLightShadow(norm,viewVec,lightDir);
	float shadow = 0.0f;

	return vec4(ambient + (1.0f - shadow) * (diffuse + specular));
}

float calcPointLightShadow(int idx, vec3 norm, vec3 viewVec, vec3 lightDir){
	vec3 lightToFrag = fs_in.FragPos - pointLights[idx].position;

	float currentDepth = length(lightToFrag);

	float minBias = 0.005f;
	float maxBias = 0.05f;
	float bias = max(maxBias * (1.0 - dot(norm,lightDir)),minBias);

	float shadow = 0.0f;
	float viewDist = length(viewVec);
	float diskRadius = (1.0f + (viewDist / pointLights[idx].farPlane)) / 30.0f;
	for(int i = 0; i < NUM_SAMPLES; i++){
		float closestDepth = texture(pointLightBuffers[idx],lightToFrag + sampleOffsetDirections[i] * diskRadius).r;
		closestDepth *= pointLights[idx].farPlane;

		if(currentDepth - bias > closestDepth){
			shadow += 1.0f;
		}
	}
	
	shadow /= NUM_SAMPLESF;
	return shadow;
}

vec4 calcPointLight(int idx,vec3 norm,vec3 viewVec,vec3 viewDir,vec4 diffMap, vec4 specMap)
{
	// ambient
	vec4 ambient = pointLights[idx].ambient * diffMap;

	// diffuse
	vec3 lightDir = normalize(fs_in.tanLights.pointLightPositions[idx] - fs_in.tanLights.FragPos);
	float diff = max(dot(norm,lightDir),0.0f);
	vec4 diffuse = pointLights[idx].diffuse * (diff * diffMap);

	//specular
	vec4 specular = vec4(0.0,0.0,0.0,1.0);
	if(diff > 0)
	{
		float dotProd = 0.0f;
		//blinn phobng model
		vec3 halfwayDir = normalize(lightDir + viewDir);
		dotProd = dot(norm,halfwayDir);
		

		float spec = pow(max(dotProd,0.0f),material.shininess * 128);
		specular = pointLights[idx].specular * (spec * specMap);
	}

	//attenuation
	float dist = length(pointLights[idx].position - fs_in.FragPos);
	float attenuation = 1.0f / (pointLights[idx].k0 + pointLights[idx].k1 * dist + pointLights[idx].k2 * (dist * dist));

	ambient *= attenuation;
	diffuse *= attenuation;
	specular *= attenuation;

	//float shadow =  calcPointLightShadow(idx,norm,viewVec,lightDir);
	float shadow = 0.0f;

	return vec4(ambient + (1.0 - shadow) * (diffuse + specular));
}

float calcSpotLightShadow(int idx, vec3 norm,vec3 viewVec, vec3 lightDir){
	vec4 fragPosLightSpace = spotLights[idx].lightSpaceMatrix * vec4(fs_in.FragPos,1.0);

	vec3 projCoords = fragPosLightSpace.xyz / fragPosLightSpace.w;

	projCoords = projCoords * 0.5 + 0.5;

	if(projCoords.z > 1.0){
		return 0.0f;
	}

	float currentDepth = projCoords.z;

	float maxBias = 0.05f;
	float minBias = 0.005f;
	float bias = max(maxBias * (1.0 - dot(norm,lightDir)),minBias);


	float shadowSum = 0.0;
	vec2 texelSize = 1.0 / textureSize(spotLightBuffers[idx],0);
	float viewDist = length(viewVec);
	float diskRadius = (1.0f + (viewDist / spotLights[idx].farPlane)) / 30.0f;
	for(int y = -1; y <= 1; y++)
	{
		for(int x = -1; x <= 1; x++)
		{
			float pcfDepth = texture(spotLightBuffers[idx],projCoords.xy + vec2(x,y) * texelSize * diskRadius).r;
			pcfDepth *= spotLights[idx].farPlane;

			shadowSum += currentDepth - bias > pcfDepth ? 1.0f : 0.0f;
		}
	}

	return shadowSum / 9.0f;
}


vec4 calcSpotLight(int idx,vec3 norm,vec3 viewVec, vec3 viewDir, vec4 diffMap, vec4 specMap)
{
	vec3 lightDir = normalize(fs_in.tanLights.spotLightPositions[idx] - fs_in.tanLights.FragPos);
	float theta = dot(lightDir,normalize(-fs_in.tanLights.spotLightDirections[idx]));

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
			//blinn phobng model
			vec3 halfwayDir = normalize(lightDir + viewDir);
			dotProd = dot(norm,halfwayDir);
			
			
			float spec = pow(max(dotProd,0.0f),material.shininess * 128);
			specular = spotLights[idx].specular * (spec * specMap);
		}
	

		//intensity
		float intensity = (theta - spotLights[idx].outerCutOff) / (spotLights[idx].cutOff - spotLights[idx].outerCutOff);
		intensity = clamp(intensity,0.0f,1.0f);
		diffuse *= intensity;
		specular *= intensity;

		//attenuation
		float dist = length(spotLights[idx].position - fs_in.FragPos);
		float attenuation = 1.0f / (spotLights[idx].k0 + spotLights[idx].k1 * dist + spotLights[idx].k2 * (dist * dist));

		ambient *= attenuation;
		diffuse *= attenuation;
		specular *= attenuation;

		//float shadow = calcSpotLightShadow(idx,norm,viewVec,lightDir);
		float shadow = 0.0f;

		return vec4(ambient + (1.0 - shadow) * (diffuse + specular));
	
	}

	else
	{
		//just render the ambietn
		return ambient;
	}
}