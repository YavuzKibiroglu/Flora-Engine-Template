
cbuffer TransformBuffer : register(b0)
{
    float4 offset;
};

struct VS_INPUT
{
    float3 pos : POSITION;
    float3 color : COLOR;
};

struct PS_INPUT
{
    float4 pos : SV_POSITION;
    float3 color : COLOR;
   
};

PS_INPUT VSMain(VS_INPUT input)
{
    PS_INPUT output;
    output.pos = float4(input.pos, 1.0f) + offset;
    output.color = input.color;
    return output;
}

float4 PSMain(PS_INPUT input) : SV_TARGET{
    return float4(input.color, 1.0f);

}