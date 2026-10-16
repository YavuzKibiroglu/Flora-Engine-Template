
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

Texture2D g_Texture : register(t0);
Texture2D g_NormalTexture : register(t1);
Texture2D g_ShadowMap : register(t2);

SamplerState g_Sampler : register(s0);
SamplerState g_ShadowSampler : register(s2);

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


float3 CalcDirectionalLight(DirectionalLightData light, float3 normal, float3 viewDir,
float4 fragPosLightSpace)
{
    float3 lightDir = normalize(-light.direction);
    float3 ambient = light.ambientStrength * light.color;

    float diff = max(dot(normal, lightDir), 0.0f);
    float3 diffuse = diff * light.color;

    float3 halfwayDir = normalize(lightDir + viewDir);
    float spec = pow(max(dot(normal, halfwayDir), 0.0f), u_Shininess);
    float3 specular = u_SpecularStrength * spec * light.color;
    
    float shadow = CalcShadow(fragPosLightSpace, normal, lightDir);

    return ambient + (1.0f - shadow) * (diffuse + specular);
}

float3 CalcPointLight(PointLightData light, float3 normal, float3 worldPos, float3 viewDir)
{
    float3 lightVec = light.position - worldPos;
    float dist = length(lightVec);

    if (dist >= light.range)
        return float3(0.0f, 0.0f, 0.0f);

    float3 lightDir = normalize(lightVec);

    float atten = saturate(1.0f - (dist / light.range));
    atten = atten * atten * light.intensity;

    float diff = max(dot(normal, lightDir), 0.0f);
    float3 diffuse = diff * light.color;

    float3 halfwayDir = normalize(lightDir + viewDir);
    float spec = pow(max(dot(normal, halfwayDir), 0.0f), u_Shininess);
    float3 specular = u_SpecularStrength * spec * light.color;

    return (diffuse + specular) * atten;
}

float3 CalcSpotLight(SpotLightData light, float3 normal, float3 worldPos, float3 viewDir)
{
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

    float diff = max(dot(normal, lightDir), 0.0f);
    float3 diffuse = diff * light.color;

    float3 halfwayDir = normalize(lightDir + viewDir);
    float spec = pow(max(dot(normal, halfwayDir), 0.0f), u_Shininess);
    float3 specular = u_SpecularStrength * spec * light.color;

    return (diffuse + specular) * atten;
}




float4 PSMain(PS_INPUT input) : SV_TARGET
{
    float4 texColor = g_Texture.Sample(g_Sampler, input.uv);
    texColor.rgb = pow(texColor.rgb, 2.2f);
    
    float3 N = normalize(input.normal);
    float3 T = normalize(input.tangent);
    float3 B = normalize(input.bitangent);
    
    float3 normalMap = g_NormalTexture.Sample(g_Sampler, input.uv).rgb;
    float3 tangentNormal = normalize(normalMap * 2.0f - 1.0f);
    float3 norm = normalize(tangentNormal.x * T + tangentNormal.y * B + tangentNormal.z * N);

    float3 viewDir = normalize(u_CameraPos - input.worldPos);

    float3 totalLight = CalcDirectionalLight(u_DirLight, norm, viewDir,input.fragPosLightSpace);

    for (int i = 0; i < u_NumPointLights; ++i)
    {
        totalLight += CalcPointLight(u_PointLights[i], norm, input.worldPos, viewDir);
    }

    for (int j = 0; j < u_NumSpotLights; ++j)
    {
        totalLight += CalcSpotLight(u_SpotLights[j], norm, input.worldPos, viewDir);
    }
    
    
    float3 finalColor = totalLight * texColor.rgb;
    finalColor = pow(finalColor, 1 / 2.2f);
    return float4(finalColor, texColor.a);
}