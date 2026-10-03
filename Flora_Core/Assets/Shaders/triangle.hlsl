
cbuffer TransformBuffer : register(b0)
{
    float4x4 u_MVP;
};

Texture2D g_Texture : register(t0);
SamplerState g_Sampler : register(s0);

struct VS_INPUT
{
    float3 pos : POSITION;
    float3 color : COLOR;
    float2 uv : TEXCOORD;
};

struct PS_INPUT
{
    float4 pos : SV_POSITION;
    float3 color : COLOR;
    float2 uv : TEXCOORD;
};

PS_INPUT VSMain(VS_INPUT input)
{
    PS_INPUT output;
    output.pos = mul(u_MVP, float4(input.pos, 1.0f));
    output.color = input.color;
    output.uv = input.uv;
    return output;
}

float4 PSMain(PS_INPUT input) : SV_TARGET{
    float4 texColor = g_Texture.Sample(g_Sampler, input.uv);
    return texColor * float4(input.color, 1.0f);

}