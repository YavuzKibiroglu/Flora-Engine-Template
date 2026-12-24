cbuffer TransformBuffer : register(b0)
{
    float4x4 u_SkyViewProj;
};

TextureCube g_Skybox : register(t0);
SamplerState g_Sampler : register(s0);

struct VS_INPUT
{
    float3 pos : POSITION;
};

struct PS_INPUT
{
    float4 clipPos : SV_Position;
    float3 localDir : TEXCOORD0;
};

PS_INPUT VSMain( VS_INPUT input )
{
    PS_INPUT output;
    output.localDir = input.pos;
    float4 clipPos = mul(u_SkyViewProj, float4(input.pos, 1.0f));
    output.clipPos = clipPos.xyww;
    return output;
}

float4 Hash43(float3 p)
{
    float4 p4 = frac(float4(p.xyzx) * float4(0.1031f, 0.1030f, 0.0973f, 0.1099f));
    p4 += dot(p4, p4.wzxy + 33.33f);
    return frac((p4.xxyz + p4.yzzw) * p4.zywx);
}

float3 StarColorFromTemp(float t)
{
    float3 coolRed   = float3(1.00f, 0.62f, 0.42f); 
    float3 warmWhite = float3(1.00f, 0.96f, 0.90f); 
    float3 hotBlue   = float3(0.72f, 0.84f, 1.00f); 
    return (t < 0.5f)
        ? lerp(coolRed, warmWhite, t * 2.0f)
        : lerp(warmWhite, hotBlue, (t - 0.5f) * 2.0f);
}

void DirToCubeFace(float3 dir, out float2 faceUV, out float faceId)
{
    float3 a = abs(dir);
    if (a.x >= a.y && a.x >= a.z)
    {
        faceUV = dir.yz / a.x;
        faceId = (dir.x > 0.0f) ? 0.0f : 1.0f;
    }
    else if (a.y >= a.z)
    {
        faceUV = dir.xz / a.y;
        faceId = (dir.y > 0.0f) ? 2.0f : 3.0f;
    }
    else
    {
        faceUV = dir.xy / a.z;
        faceId = (dir.z > 0.0f) ? 4.0f : 5.0f;
    }
}

float3 StarLayer(float2 faceUV, float faceId, float scale, float density, float pixelAngle, bool withHalo)
{
    float2 grid = faceUV * scale;
    float2 cell = floor(grid);
    float2 local = frac(grid) - 0.5f;

    float4 rnd = Hash43(float3(cell, faceId * 17.0f + scale * 0.13f));
    if (rnd.z > density)
    {
        return float3(0.0f, 0.0f, 0.0f);
    }

    float2 starOffset = (rnd.xy - 0.5f) * 0.52f;
    float dist = length(local - starOffset);

    float aaRadius = clamp(pixelAngle * scale * 0.70f, 0.025f, 0.21f);
    float brightness = pow(saturate(rnd.z / max(density, 0.0001f)), 2.2f);
    brightness = lerp(0.25f, 1.35f, 1.0f - brightness);

    float core = 1.0f - smoothstep(aaRadius * 0.35f, aaRadius, dist);

    float halo = 0.0f;
    if (withHalo)
    {
        float haloRadius = min(aaRadius * 2.4f, 0.23f);
        halo = (1.0f - smoothstep(aaRadius * 0.4f, haloRadius, dist)) * 0.28f;
    }

    float3 tint = StarColorFromTemp(rnd.w);
    return tint * (core + halo) * brightness;
}

float4 PSMain(PS_INPUT input) : SV_TARGET
{
    float3 dir = normalize(input.localDir);

    float3 rawNebula = g_Skybox.SampleLevel(g_Sampler, dir, 3.0f).rgb;
    float3 nebula = max(rawNebula - 0.018f, 0.0f);
    nebula = pow(nebula, 1.15f) * 0.95f;

    float galacticBand = saturate(dot(rawNebula, float3(0.30f, 0.50f, 0.85f)) * 3.2f);

    float pixelAngle = length(fwidth(dir));
    float2 faceUV;
    float faceId;
    DirToCubeFace(dir, faceUV, faceId);

    float3 stars = float3(0.0f, 0.0f, 0.0f);
    stars += StarLayer(faceUV, faceId,  85.0f, lerp(0.035f, 0.09f, galacticBand), pixelAngle, true);
    stars += StarLayer(faceUV, faceId, 195.0f, lerp(0.055f, 0.18f, galacticBand), pixelAngle, false) * 0.80f;
    stars += StarLayer(faceUV, faceId, 370.0f, lerp(0.030f, 0.24f, galacticBand), pixelAngle, false) * 0.50f;

    return float4(nebula + stars, 1.0f);
}