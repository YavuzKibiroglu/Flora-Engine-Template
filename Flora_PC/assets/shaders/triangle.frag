#version 330

struct DirectionalLightData
{
    vec3 direction;
    float ambientStrength;
    vec3 color;
    float padding;
};

struct PointLightData
{
    vec3 position;
    float range;
    vec3 color;
    float intensity;
};

struct SpotLightData
{
    vec3 position;
    float range;
    vec3 direction;
    float innerCutoff;
    vec3 color;
    float outerCutoff;
};

layout(std140) uniform type_LightBuffer
{
    DirectionalLightData u_DirLight;
    PointLightData u_PointLights[4];
    SpotLightData u_SpotLights[4];
    layout(row_major) mat4 u_LightSpaceMatrix;
    vec3 u_CameraPos;
    float u_SpecularStrength;
    int u_NumPointLights;
    int u_NumSpotLights;
    float u_Shininess;
    float u_Pad;
    vec2 u_ShadowTexelSize;
    vec2 u_Pad2;
} LightBuffer;

uniform sampler2D SPIRV_Cross_Combinedg_Textureg_Sampler;
uniform sampler2D SPIRV_Cross_Combinedg_NormalTextureg_Sampler;
uniform sampler2D SPIRV_Cross_Combinedg_ShadowMapg_ShadowSampler;

in vec3 out_var_POSITION;
in vec3 out_var_NORMAL;
in vec2 out_var_TEXCOORD;
in vec3 out_var_TANGENT;
in vec3 out_var_BITANGENT;
in vec4 out_var_TEXCOORD1;
layout(location = 0) out vec4 out_var_SV_TARGET;

void main()
{
    vec4 _90 = texture(SPIRV_Cross_Combinedg_Textureg_Sampler, out_var_TEXCOORD);
    vec4 _99 = texture(SPIRV_Cross_Combinedg_NormalTextureg_Sampler, out_var_TEXCOORD);
    vec3 _103 = normalize((_99.xyz * 2.0) - vec3(1.0));
    vec3 _112 = normalize(((normalize(out_var_TANGENT) * _103.x) + (normalize(out_var_BITANGENT) * _103.y)) + (normalize(out_var_NORMAL) * _103.z));
    vec3 _116 = normalize(LightBuffer.u_CameraPos - out_var_POSITION);
    vec3 _125 = normalize(-LightBuffer.u_DirLight.direction);
    float _127 = dot(_112, _125);
    float _132 = dot(_112, normalize(_125 + _116));
    float _212;
    do
    {
        vec3 _146 = out_var_TEXCOORD1.xyz / vec3(out_var_TEXCOORD1.w);
        float _149 = (_146.x * 0.5) + 0.5;
        float _152 = (_146.y * 0.5) + 0.5;
        vec2 _153 = vec2(_149, _152);
        float _154 = _146.z;
        bool _159;
        if (!(_154 > 1.0))
        {
            _159 = _149 < 0.0;
        }
        else
        {
            _159 = true;
        }
        bool _164;
        if (!_159)
        {
            _164 = _149 > 1.0;
        }
        else
        {
            _164 = true;
        }
        bool _169;
        if (!_164)
        {
            _169 = _152 < 0.0;
        }
        else
        {
            _169 = true;
        }
        bool _174;
        if (!_169)
        {
            _174 = _152 > 1.0;
        }
        else
        {
            _174 = true;
        }
        if (_174)
        {
            _212 = 0.0;
            break;
        }
        float _178 = 0.004999999888241291046142578125 * (1.0 - _127);
        float _179 = isnan(0.001000000047497451305389404296875) ? _178 : (isnan(_178) ? 0.001000000047497451305389404296875 : max(_178, 0.001000000047497451305389404296875));
        float _183;
        int _186;
        _183 = 0.0;
        _186 = -1;
        float _184;
        for (; _186 <= 1; _183 = _184, _186++)
        {
            _184 = _183;
            for (int _194 = -1; _194 <= 1; )
            {
                _184 += float((_154 - _179) > texture(SPIRV_Cross_Combinedg_ShadowMapg_ShadowSampler, _153 + (vec2(float(_186), float(_194)) * LightBuffer.u_ShadowTexelSize)).x);
                _194++;
                continue;
            }
        }
        _212 = _183 * 0.111111111938953399658203125;
        break;
    } while(false);
    vec3 _218;
    _218 = (LightBuffer.u_DirLight.color * LightBuffer.u_DirLight.ambientStrength) + (((LightBuffer.u_DirLight.color * (isnan(0.0) ? _127 : (isnan(_127) ? 0.0 : max(_127, 0.0)))) + (LightBuffer.u_DirLight.color * (LightBuffer.u_SpecularStrength * pow(isnan(0.0) ? _132 : (isnan(_132) ? 0.0 : max(_132, 0.0)), LightBuffer.u_Shininess)))) * (1.0 - _212));
    vec3 _219;
    for (int _221 = 0; _221 < LightBuffer.u_NumPointLights; _218 = _219, _221++)
    {
        vec3 _262;
        do
        {
            vec3 _239 = LightBuffer.u_PointLights[_221].position - out_var_POSITION;
            float _240 = length(_239);
            if (_240 >= LightBuffer.u_PointLights[_221].range)
            {
                _262 = vec3(0.0);
                break;
            }
            vec3 _244 = normalize(_239);
            float _247 = clamp(1.0 - (_240 / LightBuffer.u_PointLights[_221].range), 0.0, 1.0);
            float _250 = dot(_112, _244);
            float _255 = dot(_112, normalize(_244 + _116));
            _262 = ((LightBuffer.u_PointLights[_221].color * (isnan(0.0) ? _250 : (isnan(_250) ? 0.0 : max(_250, 0.0)))) + (LightBuffer.u_PointLights[_221].color * (LightBuffer.u_SpecularStrength * pow(isnan(0.0) ? _255 : (isnan(_255) ? 0.0 : max(_255, 0.0)), LightBuffer.u_Shininess)))) * ((_247 * _247) * LightBuffer.u_PointLights[_221].intensity);
            break;
        } while(false);
        _219 = _218 + _262;
    }
    vec3 _264;
    _264 = _218;
    vec3 _265;
    for (int _267 = 0; _267 < LightBuffer.u_NumSpotLights; _264 = _265, _267++)
    {
        vec3 _322;
        do
        {
            vec3 _289 = LightBuffer.u_SpotLights[_267].position - out_var_POSITION;
            float _290 = length(_289);
            if (_290 >= LightBuffer.u_SpotLights[_267].range)
            {
                _322 = vec3(0.0);
                break;
            }
            vec3 _294 = normalize(_289);
            float _301 = clamp((dot(_294, normalize(-LightBuffer.u_SpotLights[_267].direction)) - LightBuffer.u_SpotLights[_267].outerCutoff) / (LightBuffer.u_SpotLights[_267].innerCutoff - LightBuffer.u_SpotLights[_267].outerCutoff), 0.0, 1.0);
            if (_301 <= 0.0)
            {
                _322 = vec3(0.0);
                break;
            }
            float _307 = clamp(1.0 - (_290 / LightBuffer.u_SpotLights[_267].range), 0.0, 1.0);
            float _310 = dot(_112, _294);
            float _315 = dot(_112, normalize(_294 + _116));
            _322 = ((LightBuffer.u_SpotLights[_267].color * (isnan(0.0) ? _310 : (isnan(_310) ? 0.0 : max(_310, 0.0)))) + (LightBuffer.u_SpotLights[_267].color * (LightBuffer.u_SpecularStrength * pow(isnan(0.0) ? _315 : (isnan(_315) ? 0.0 : max(_315, 0.0)), LightBuffer.u_Shininess)))) * ((_307 * _307) * _301);
            break;
        } while(false);
        _265 = _264 + _322;
    }
    out_var_SV_TARGET = vec4(pow(_264 * pow(_90.xyz, vec3(2.2000000476837158203125)).xyz, vec3(0.454545438289642333984375)), _90.w);
}

