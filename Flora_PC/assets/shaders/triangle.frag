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

uniform sampler2D SPIRV_Cross_Combinedg_Albedog_Sampler;
uniform sampler2D SPIRV_Cross_Combinedg_NormalTextureg_Sampler;
uniform sampler2D SPIRV_Cross_Combinedg_MetallicMapg_Sampler;
uniform sampler2D SPIRV_Cross_Combinedg_AOMapg_Sampler;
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
    float _156;
    vec4 _101 = texture(SPIRV_Cross_Combinedg_Albedog_Sampler, out_var_TEXCOORD);
    vec4 _110 = texture(SPIRV_Cross_Combinedg_NormalTextureg_Sampler, out_var_TEXCOORD);
    vec3 _114 = normalize((_110.xyz * 2.0) - vec3(1.0));
    vec3 _123 = normalize(((normalize(out_var_TANGENT) * _114.x) + (normalize(out_var_BITANGENT) * _114.y)) + (normalize(out_var_NORMAL) * _114.z));
    vec4 _127 = texture(SPIRV_Cross_Combinedg_MetallicMapg_Sampler, out_var_TEXCOORD);
    float _128 = _127.z;
    vec4 _132 = texture(SPIRV_Cross_Combinedg_MetallicMapg_Sampler, out_var_TEXCOORD);
    float _133 = _132.y;
    vec4 _137 = texture(SPIRV_Cross_Combinedg_AOMapg_Sampler, out_var_TEXCOORD);
    float _139 = isnan(0.039999999105930328369140625) ? _133 : (isnan(_133) ? 0.039999999105930328369140625 : max(_133, 0.039999999105930328369140625));
    vec3 _143 = normalize(LightBuffer.u_CameraPos - out_var_POSITION);
    vec3 _149 = pow(_101.xyz, vec3(2.2000000476837158203125)).xyz;
    vec3 _151 = normalize(-LightBuffer.u_DirLight.direction);
    vec3 _153 = mix(vec3(0.039999999105930328369140625), _149, vec3(_128));
    vec3 _210;
    do
    {
        _156 = dot(_123, _151);
        float _157 = isnan(0.0) ? _156 : (isnan(_156) ? 0.0 : max(_156, 0.0));
        if (_157 <= 0.0)
        {
            _210 = vec3(0.0);
            break;
        }
        vec3 _162 = normalize(_143 + _151);
        float _163 = _139 * _139;
        float _164 = _163 * _163;
        float _165 = dot(_123, _162);
        float _166 = isnan(0.0) ? _165 : (isnan(_165) ? 0.0 : max(_165, 0.0));
        float _170 = ((_166 * _166) * (_164 - 1.0)) + 1.0;
        float _174 = dot(_123, _143);
        float _175 = isnan(0.0) ? _174 : (isnan(_174) ? 0.0 : max(_174, 0.0));
        float _176 = _139 + 1.0;
        float _178 = (_176 * _176) * 0.125;
        float _179 = 1.0 - _178;
        float _187 = dot(_162, _143);
        vec3 _194 = _153 + ((vec3(1.0) - _153) * pow(clamp(1.0 - (isnan(0.0) ? _187 : (isnan(_187) ? 0.0 : max(_187, 0.0))), 0.0, 1.0), 5.0));
        _210 = ((((((vec3(1.0) - _194) * (1.0 - _128)) * _149) * vec3(0.3183098733425140380859375)) + ((_194 * ((_164 / ((3.1415927410125732421875 * _170) * _170)) * ((_157 / ((_157 * _179) + _178)) * (_175 / ((_175 * _179) + _178))))) / vec3(((4.0 * _175) * _157) + 0.001000000047497451305389404296875))) * LightBuffer.u_DirLight.color) * _157;
        break;
    } while(false);
    float _282;
    do
    {
        vec3 _216 = out_var_TEXCOORD1.xyz / vec3(out_var_TEXCOORD1.w);
        float _219 = (_216.x * 0.5) + 0.5;
        float _222 = (_216.y * 0.5) + 0.5;
        vec2 _223 = vec2(_219, _222);
        float _224 = _216.z;
        bool _229;
        if (!(_224 > 1.0))
        {
            _229 = _219 < 0.0;
        }
        else
        {
            _229 = true;
        }
        bool _234;
        if (!_229)
        {
            _234 = _219 > 1.0;
        }
        else
        {
            _234 = true;
        }
        bool _239;
        if (!_234)
        {
            _239 = _222 < 0.0;
        }
        else
        {
            _239 = true;
        }
        bool _244;
        if (!_239)
        {
            _244 = _222 > 1.0;
        }
        else
        {
            _244 = true;
        }
        if (_244)
        {
            _282 = 0.0;
            break;
        }
        float _248 = 0.004999999888241291046142578125 * (1.0 - _156);
        float _249 = isnan(0.001000000047497451305389404296875) ? _248 : (isnan(_248) ? 0.001000000047497451305389404296875 : max(_248, 0.001000000047497451305389404296875));
        float _253;
        int _256;
        _253 = 0.0;
        _256 = -1;
        float _254;
        for (; _256 <= 1; _253 = _254, _256++)
        {
            _254 = _253;
            for (int _264 = -1; _264 <= 1; )
            {
                _254 += float((_224 - _249) > texture(SPIRV_Cross_Combinedg_ShadowMapg_ShadowSampler, _223 + (vec2(float(_256), float(_264)) * LightBuffer.u_ShadowTexelSize)).x);
                _264++;
                continue;
            }
        }
        _282 = _253 * 0.111111111938953399658203125;
        break;
    } while(false);
    vec3 _286;
    _286 = _210 * (1.0 - _282);
    vec3 _287;
    for (int _289 = 0; _289 < LightBuffer.u_NumPointLights; _286 = _287, _289++)
    {
        vec3 _381;
        do
        {
            vec3 _307 = LightBuffer.u_PointLights[_289].position - out_var_POSITION;
            float _308 = length(_307);
            if (_308 >= LightBuffer.u_PointLights[_289].range)
            {
                _381 = vec3(0.0);
                break;
            }
            vec3 _312 = normalize(_307);
            float _313 = _308 * _308;
            float _319 = clamp(1.0 - pow(_308 / LightBuffer.u_PointLights[_289].range, 4.0), 0.0, 1.0);
            vec3 _380;
            do
            {
                float _326 = dot(_123, _312);
                float _327 = isnan(0.0) ? _326 : (isnan(_326) ? 0.0 : max(_326, 0.0));
                if (_327 <= 0.0)
                {
                    _380 = vec3(0.0);
                    break;
                }
                vec3 _332 = normalize(_143 + _312);
                float _333 = _139 * _139;
                float _334 = _333 * _333;
                float _335 = dot(_123, _332);
                float _336 = isnan(0.0) ? _335 : (isnan(_335) ? 0.0 : max(_335, 0.0));
                float _340 = ((_336 * _336) * (_334 - 1.0)) + 1.0;
                float _344 = dot(_123, _143);
                float _345 = isnan(0.0) ? _344 : (isnan(_344) ? 0.0 : max(_344, 0.0));
                float _346 = _139 + 1.0;
                float _348 = (_346 * _346) * 0.125;
                float _349 = 1.0 - _348;
                float _357 = dot(_332, _143);
                vec3 _364 = _153 + ((vec3(1.0) - _153) * pow(clamp(1.0 - (isnan(0.0) ? _357 : (isnan(_357) ? 0.0 : max(_357, 0.0))), 0.0, 1.0), 5.0));
                _380 = ((((((vec3(1.0) - _364) * (1.0 - _128)) * _149) * vec3(0.3183098733425140380859375)) + ((_364 * ((_334 / ((3.1415927410125732421875 * _340) * _340)) * ((_327 / ((_327 * _349) + _348)) * (_345 / ((_345 * _349) + _348))))) / vec3(((4.0 * _345) * _327) + 0.001000000047497451305389404296875))) * ((LightBuffer.u_PointLights[_289].color * LightBuffer.u_PointLights[_289].intensity) * ((1.0 / (isnan(0.00999999977648258209228515625) ? _313 : (isnan(_313) ? 0.00999999977648258209228515625 : max(_313, 0.00999999977648258209228515625)))) * (_319 * _319)))) * _327;
                break;
            } while(false);
            _381 = _380;
            break;
        } while(false);
        _287 = _286 + _381;
    }
    vec3 _383;
    _383 = _286;
    vec3 _384;
    for (int _386 = 0; _386 < LightBuffer.u_NumSpotLights; _383 = _384, _386++)
    {
        vec3 _487;
        do
        {
            vec3 _408 = LightBuffer.u_SpotLights[_386].position - out_var_POSITION;
            float _409 = length(_408);
            if (_409 >= LightBuffer.u_SpotLights[_386].range)
            {
                _487 = vec3(0.0);
                break;
            }
            vec3 _413 = normalize(_408);
            float _420 = clamp((dot(_413, normalize(-LightBuffer.u_SpotLights[_386].direction)) - LightBuffer.u_SpotLights[_386].outerCutoff) / (LightBuffer.u_SpotLights[_386].innerCutoff - LightBuffer.u_SpotLights[_386].outerCutoff), 0.0, 1.0);
            if (_420 <= 0.0)
            {
                _487 = vec3(0.0);
                break;
            }
            float _426 = clamp(1.0 - (_409 / LightBuffer.u_SpotLights[_386].range), 0.0, 1.0);
            vec3 _486;
            do
            {
                float _432 = dot(_123, _413);
                float _433 = isnan(0.0) ? _432 : (isnan(_432) ? 0.0 : max(_432, 0.0));
                if (_433 <= 0.0)
                {
                    _486 = vec3(0.0);
                    break;
                }
                vec3 _438 = normalize(_143 + _413);
                float _439 = _139 * _139;
                float _440 = _439 * _439;
                float _441 = dot(_123, _438);
                float _442 = isnan(0.0) ? _441 : (isnan(_441) ? 0.0 : max(_441, 0.0));
                float _446 = ((_442 * _442) * (_440 - 1.0)) + 1.0;
                float _450 = dot(_123, _143);
                float _451 = isnan(0.0) ? _450 : (isnan(_450) ? 0.0 : max(_450, 0.0));
                float _452 = _139 + 1.0;
                float _454 = (_452 * _452) * 0.125;
                float _455 = 1.0 - _454;
                float _463 = dot(_438, _143);
                vec3 _470 = _153 + ((vec3(1.0) - _153) * pow(clamp(1.0 - (isnan(0.0) ? _463 : (isnan(_463) ? 0.0 : max(_463, 0.0))), 0.0, 1.0), 5.0));
                _486 = ((((((vec3(1.0) - _470) * (1.0 - _128)) * _149) * vec3(0.3183098733425140380859375)) + ((_470 * ((_440 / ((3.1415927410125732421875 * _446) * _446)) * ((_433 / ((_433 * _455) + _454)) * (_451 / ((_451 * _455) + _454))))) / vec3(((4.0 * _451) * _433) + 0.001000000047497451305389404296875))) * (LightBuffer.u_SpotLights[_386].color * ((_426 * _426) * _420))) * _433;
                break;
            } while(false);
            _487 = _486;
            break;
        } while(false);
        _384 = _383 + _487;
    }
    vec3 _490 = _383 + ((vec3(0.02999999932944774627685546875) * _149) * _137.x);
    out_var_SV_TARGET = vec4(pow(_490 / (_490 + vec3(1.0)), vec3(0.454545438289642333984375)), _101.w);
}

