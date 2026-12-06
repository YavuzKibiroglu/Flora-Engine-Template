
static const float PI = 3.14159265359f;


cbuffer TransformBuffer : register(b0)
{
    float4x4 u_MVP;
    float4x4 u_Model;
};

struct DirectionalLightData
{
    float3 direction;
    float ambientStrength;
    float3 color;
    float padding;
};

struct PointLightData
{
    float3 position;
    float range;
    float3 color;
    float intensity;
};

struct SpotLightData
{
    float3 position;
    float range; 
    float3 direction;
    float innerCutoff;
    float3 color;
    float outerCutoff; 
}; 

cbuffer LightBuffer : register(b1)
{
    DirectionalLightData u_DirLight;
    PointLightData u_PointLights[4];
    SpotLightData u_SpotLights[4];
    float4x4 u_LightSpaceMatrix;
    float3 u_CameraPos;
    float u_SpecularStrength;
    int u_NumPointLights;
    int u_NumSpotLights;
    float u_Shininess;
    float u_Pad;
    float2 u_ShadowTexelSize;
    float2 u_Pad2; 
};

//Texture2D g_Texture : register(t0);
Texture2D g_Albedo : register(t0);
Texture2D g_NormalTexture : register(t1);
Texture2D g_MetallicMap : register(t2);
//Texture2D g_RoughnessMap : register(t3);
Texture2D g_AOMap : register(t4);
Texture2D g_ShadowMap : register(t5);

SamplerState g_Sampler : register(s0);
SamplerState g_ShadowSampler : register(s5);

struct VS_INPUT
{
    float3 pos : POSITION;
    float3 normal : NORMAL;
    float2 uv : TEXCOORD;
    float3 tangent : TANGENT;
};

struct PS_INPUT
{
    float4 clipPos : SV_POSITION;
    float3 worldPos : POSITION;
    float3 normal : NORMAL;
    float2 uv : TEXCOORD;
    float3 tangent : TANGENT;
    float3 bitangent : BITANGENT;
    float4 fragPosLightSpace : TEXCOORD1;
};

PS_INPUT VSMain(VS_INPUT input)
{
    PS_INPUT output;
    
    output.clipPos = mul(u_MVP, float4(input.pos, 1.0f));
    output.worldPos = mul(u_Model, float4(input.pos, 1.0f)).xyz;
    
    float3 N = normalize(mul((float3x3) u_Model, input.normal));
    float3 T = normalize(mul((float3x3) u_Model, input.tangent));
    T = normalize(T - dot(T, N) * N);
    float3 B = cross(N, T);
    
    output.fragPosLightSpace = mul(u_LightSpaceMatrix, float4(output.worldPos, 1.0f));
    
    output.normal = N;
    output.tangent = T;
    output.bitangent = B;
    output.uv = input.uv;
    
    return output;

}


float3 fresnelSchlick(float cosTheta, float3 F0)
{
    return F0 + (1.0f - F0) * pow(clamp(1.0f - cosTheta,0.0f,1.0f),5.0f);
}

float DistributionGGX(float3 N, float3 H, float roughness)
{
    float a = roughness * roughness;
    float a2 = a * a;
    float NdotH = max(dot(N, H), 0.0f);
    float NdotH2 = NdotH * NdotH;
    
    float denom = (NdotH2 * (a2 - 1.0f) + 1.0f);
    denom = PI * denom * denom;
    
    return a2 / denom;
}

float GeometrySchlickGGX(float NdotV, float roughness)
{
    float r = (roughness + 1.0f);
    float k = (r * r) / 8.0f;
    
    float denom = NdotV * (1.0f - k) + k;
    return NdotV / denom;
}

float GeometrySmith(float3 N, float3 V, float3 L, float roughness)
{
    float NdotV = max(dot(N, V), 0.0f);
    float NdotL = max(dot(N, L), 0.0f);
    float ggx2 = GeometrySchlickGGX(NdotV, roughness);
    float ggx1 = GeometrySchlickGGX(NdotL, roughness);
    
    return ggx1 * ggx2;
}


float CalcShadow(float4 fragPosLightSpace, float3 normal, float3 lightDir)
{
    float3 projCoords = fragPosLightSpace.xyz / fragPosLightSpace.w;
    
    float2 shadowUV;
    shadowUV.x = projCoords.x * 0.5f + 0.5f;
#ifdef __spirv__
    shadowUV.y = projCoords.y * 0.5f + 0.5f;
#else
    shadowUV.y = -projCoords.y * 0.5f + 0.5f;
#endif
    
    if (projCoords.z > 1.0f ||
        shadowUV.x < 0.0f ||
        shadowUV.x > 1.0f ||
        shadowUV.y < 0.0f || shadowUV.y > 1.0f)
    {
        return 0.0f;
    }
    
    
    float currentDepth = projCoords.z;
    
    float bias = max(0.005f * (1.0f - dot(normal, lightDir)), 0.001f);
    
    float shadow = 0.0f;
    float2 texelSize = u_ShadowTexelSize;
    
    for (int x = -1; x <= 1; ++x)
    {
        for (int y = -1; y <= 1; ++y)
        {
            float pcfDepth = g_ShadowMap.Sample(g_ShadowSampler, shadowUV + float2(x, y) * texelSize).r;
            shadow += (currentDepth - bias > pcfDepth) ? 1.0f : 0.0f;
        }

    }
    
    shadow /= 9.0f;

    return shadow;
}

float3 EvaluatePBR(float3 N, float3 V, float3 L, float3 radiance,
                   float3 albedo, float metallic, float roughness, float3 F0)
{
    float NdotL = max(dot(N, L), 0.0f);
    if (NdotL <= 0.0f)
        return float3(0.0f, 0.0f, 0.0f);

    float3 H = normalize(V + L);

    float NDF = DistributionGGX(N, H, roughness);
    float G   = GeometrySmith(N, V, L, roughness);
    float3 F  = fresnelSchlick(max(dot(H, V), 0.0f), F0);

    float3 kS = F;
    float3 kD = (float3(1.0f, 1.0f, 1.0f) - kS) * (1.0f - metallic);

    float3 numerator  = NDF * G * F;
    float denominator = 4.0f * max(dot(N, V), 0.0f) * NdotL + 0.001f;
    float3 specular   = numerator / denominator;

    return (kD * albedo / PI + specular) * radiance * NdotL;
}

float3 CalcDirectionalLight(DirectionalLightData light, float3 normal, float3 viewDir,
float4 fragPosLightSpace, float3 albedo, float metallic, float roughness, float ao)
{
    float3 lightDir = normalize(-light.direction);
    
    float3 N = normal;
    float3 V = viewDir;
    
    float3 F0 = float3(0.04f, 0.04f, 0.04f);
    F0 = lerp(F0, albedo, metallic);

    //float diff = max(dot(normal, lightDir), 0.0f);
    //float3 diffuse = diff * light.color;

    //float3 halfwayDir = normalize(lightDir + viewDir);
    //float spec = pow(max(dot(normal, halfwayDir), 0.0f), u_Shininess);
    //float3 specular = u_SpecularStrength * spec * light.color;
    
    float3 Lo = float3(0.0f, 0.0f, 0.0f);
    
    Lo +=EvaluatePBR(N, V, lightDir, light.color, albedo, metallic, roughness, F0);
    
    float shadow = CalcShadow(fragPosLightSpace, normal, lightDir);

    return  (1.0f - shadow) * Lo;
}

float3 CalcPointLight(PointLightData light, float3 normal, float3 worldPos, float3 viewDir,float3 albedo, float metallic,float roughness,float ao)
{
    float3 lightVec = light.position - worldPos;
    float dist = length(lightVec);

    if (dist >= light.range)
        return float3(0.0f, 0.0f, 0.0f);

    //float3 lightDir = normalize(lightVec);

    //float atten = saturate(1.0f - (dist / light.range));
    //atten = atten * atten * light.intensity;

    //float diff = max(dot(normal, lightDir), 0.0f);
    //float3 diffuse = diff * light.color;

    //float3 halfwayDir = normalize(lightDir + viewDir);
    //float spec = pow(max(dot(normal, halfwayDir), 0.0f), u_Shininess);
    //float3 specular = u_SpecularStrength * spec * light.color;
    
    float3 N = normal;
    float3 V = viewDir;
    
    float3 F0 = float3(0.04f,0.04f,0.04f);
    F0 = lerp(F0, albedo, metallic);
    
    float3 Lo = float3(0.0f, 0.0f, 0.0f);
    
    float3 L = normalize(lightVec);
    
    float attenuation = 1.0f / max(dist * dist, 0.01f);
    float smoothWin = saturate(1.0f - pow(dist / light.range, 4.0f));
    attenuation *= smoothWin * smoothWin;
    
    //float3 ambient = float3(0.03f) * albedo * ao;
    
    Lo += EvaluatePBR(N, V, L, light.color * light.intensity * attenuation, albedo, metallic, roughness, F0);
    
    float3 color = Lo;
    
    return color;
}

float3 CalcSpotLight(SpotLightData light, float3 normal, float3 worldPos, float3 viewDir, float3 albedo, float metallic,float roughness,float ao)
{
    float3 N = normal;
    float3 V = viewDir;
    
    float3 lightVec = light.position - worldPos;
    float dist = length(lightVec);

    if (dist >= light.range)
        return float3(0.0f, 0.0f, 0.0f);

    float3 lightDir = normalize(lightVec);

    float cosTheta = dot(lightDir, normalize(-light.direction));
    float spotFactor = clamp((cosTheta - light.outerCutoff) /
                             (light.innerCutoff - light.outerCutoff), 0.0f, 1.0f);

    if (spotFactor <= 0.0f)
        return float3(0.0f, 0.0f, 0.0f);

    float atten = saturate(1.0f - (dist / light.range));
    atten = atten * atten * spotFactor;

    //float diff = max(dot(normal, lightDir), 0.0f);
    //float3 diffuse = diff * light.color;

    //float3 halfwayDir = normalize(lightDir + viewDir);
    //float spec = pow(max(dot(normal, halfwayDir), 0.0f), u_Shininess);
    //float3 specular = u_SpecularStrength * spec * light.color;
    
    float3 F0 = float3(0.04f,0.04f,0.04f);
    F0 = lerp(F0, albedo, metallic);
    
    float3 Lo = float3(0.0f,0.0f,0.0f);
    
    Lo += EvaluatePBR(N, V, lightDir, light.color * atten, albedo, metallic, roughness, F0);

    return Lo;
}




float4 PSMain(PS_INPUT input) : SV_TARGET
{
    float4 texColor = g_Albedo.Sample(g_Sampler, input.uv);
    texColor.rgb = pow(texColor.rgb, 2.2f);
    
    float3 N = normalize(input.normal);
    float3 T = normalize(input.tangent);
    float3 B = normalize(input.bitangent);
    
    float3 normalMap = g_NormalTexture.Sample(g_Sampler, input.uv).rgb;
    float3 tangentNormal = normalize(normalMap * 2.0f - 1.0f);
    float3 norm = normalize(tangentNormal.x * T + tangentNormal.y * B + tangentNormal.z * N);
    
    float metallic = g_MetallicMap.Sample(g_Sampler, input.uv).b;
    float roughness = g_MetallicMap.Sample(g_Sampler, input.uv).g;
    float ao = g_AOMap.Sample(g_Sampler, input.uv).r;
    
    roughness = max(roughness, 0.04f);

    float3 viewDir = normalize(u_CameraPos - input.worldPos);

    float3 totalLight = CalcDirectionalLight(u_DirLight, norm, viewDir,input.fragPosLightSpace, texColor.rgb, metallic, roughness, ao);

    for (int i = 0; i < u_NumPointLights; ++i)
    {
        totalLight += CalcPointLight(u_PointLights[i], norm, input.worldPos, viewDir, texColor.rgb, metallic, roughness, ao);
    }

    for (int j = 0; j < u_NumSpotLights; ++j)
    {
        totalLight += CalcSpotLight(u_SpotLights[j], norm, input.worldPos, viewDir, texColor.rgb, metallic, roughness, ao);
    }
    
    float3 ambient = float3(0.03f,0.03f,0.03f) * texColor.rgb * ao;
    totalLight += ambient;
    
    float3 finalColor = totalLight;
    finalColor = finalColor / (finalColor + float3(1.0f, 1.0f, 1.0f));
    finalColor = pow(finalColor, 1 / 2.2f);
    return float4(finalColor, texColor.a);
}