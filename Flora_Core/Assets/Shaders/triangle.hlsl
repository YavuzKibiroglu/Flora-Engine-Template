
cbuffer TransformBuffer : register(b0)
{
    float4x4 u_MVP;
    float4x4 u_Model;
};

cbuffer LightBuffer : register(b1)
{
    float3 u_LightDir;
    float u_AmbientStrength;
    float3 u_LightColor;
    float u_SpecularStrength;
    float3 u_CameraPos;
    float u_Shininess;
};

Texture2D g_Texture : register(t0);
SamplerState g_Sampler : register(s0);

struct VS_INPUT
{
    float3 pos : POSITION;
    float3 normal : NORMAL;
    float2 uv : TEXCOORD;
};

struct PS_INPUT
{
    float4 clipPos : SV_POSITION;
    float3 worldPos : POSITION;
    float3 normal : NORMAL;
    float2 uv : TEXCOORD;
};

PS_INPUT VSMain(VS_INPUT input)
{
    PS_INPUT output;
    
    output.clipPos = mul(u_MVP, float4(input.pos, 1.0f));
    output.worldPos = mul(u_Model, float4(input.pos, 1.0f)).xyz;
    output.normal = normalize(mul((float3x3) u_Model, input.normal));
    output.uv = input.uv;
    
    return output;

}

float4 PSMain(PS_INPUT input) : SV_TARGET{
    
    float4 texColor = g_Texture.Sample(g_Sampler, input.uv);
    
    float3 norm = normalize(input.normal);
    float3 lightDir = normalize(-u_LightDir);
    
    float3 ambient = u_AmbientStrength * u_LightColor;
    
    float diff = max(dot(norm, lightDir), 0.0f);
    float3 diffuse = diff * u_LightColor;
    
    float3 viewDir = normalize(u_CameraPos - input.worldPos);
    float3 halfwayDir = normalize(lightDir + viewDir);
    float spec = pow(max(dot(norm, halfwayDir), 0.0f), u_Shininess);
    float3 specular = u_SpecularStrength * spec * u_LightColor;
    
    float3 finalLightning = ambient + diffuse + specular;
    return float4(finalLightning * texColor.rgb, texColor.a);

}