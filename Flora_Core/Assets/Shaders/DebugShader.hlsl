
cbuffer TransformBuffer : register(b0)
{
    float4x4 u_ViewProj;
};

struct VS_INPUT
{
    float3 pos : POSITION;
    float3 color : COLOR;
};

struct PS_INPUT
{
    float4 pos : SV_Position;
    float3 color : COLOR;
};

PS_INPUT VSMain(VS_INPUT input)
{
    PS_INPUT output;
    output.pos = mul(u_ViewProj,float4(input.pos, 1.0f));
    output.color = input.color;
    return output;
}

float4 PSMain(PS_INPUT input) : SV_TARGET
{
    return float4(input.color, 1.0f);
}