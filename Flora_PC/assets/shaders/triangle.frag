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
uniform sampler2D SPIRV_Cross_Combinedg_RoughnessMapg_Sampler;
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
    float _157;
    vec4 _102 = texture(SPIRV_Cross_Combinedg_Albedog_Sampler, out_var_TEXCOORD);
    vec4 _111 = texture(SPIRV_Cross_Combinedg_NormalTextureg_Sampler, out_var_TEXCOORD);
    vec3 _115 = normalize((_111.xyz * 2.0) - vec3(1.0));
    vec3 _124 = normalize(((normalize(out_var_TANGENT) * _115.x) + (normalize(out_var_BITANGENT) * _115.y)) + (normalize(out_var_NORMAL) * _115.z));
    vec4 _128 = texture(SPIRV_Cross_Combinedg_MetallicMapg_Sampler, out_var_TEXCOORD);
    float _129 = _128.x;
    vec4 _133 = texture(SPIRV_Cross_Combinedg_RoughnessMapg_Sampler, out_var_TEXCOORD);
    float _134 = _133.x;
    vec4 _138 = texture(SPIRV_Cross_Combinedg_AOMapg_Sampler, out_var_TEXCOORD);
    float _140 = isnan(0.039999999105930328369140625) ? _134 : (isnan(_134) ? 0.039999999105930328369140625 : max(_134, 0.039999999105930328369140625));
    vec3 _144 = normalize(LightBuffer.u_CameraPos - out_var_POSITION);
    vec3 _150 = pow(_102.xyz, vec3(2.2000000476837158203125)).xyz;
    vec3 _152 = normalize(-LightBuffer.u_DirLight.direction);
    vec3 _154 = mix(vec3(0.039999999105930328369140625), _150, vec3(_129));
    vec3 _211;
    do
    {
        _157 = dot(_124, _152);
        float _158 = isnan(0.0) ? _157 : (isnan(_157) ? 0.0 : max(_157, 0.0));
        if (_158 <= 0.0)
        {
            _211 = vec3(0.0);
            break;
        }
        vec3 _163 = normalize(_144 + _152);
        float _164 = _140 * _140;
        float _165 = _164 * _164;
        float _166 = dot(_124, _163);
        float _167 = isnan(0.0) ? _166 : (isnan(_166) ? 0.0 : max(_166, 0.0));
        float _171 = ((_167 * _167) * (_165 - 1.0)) + 1.0;
        float _175 = dot(_124, _144);
        float _176 = isnan(0.0) ? _175 : (isnan(_175) ? 0.0 : max(_175, 0.0));
        float _177 = _140 + 1.0;
        float _179 = (_177 * _177) * 0.125;
        float _180 = 1.0 - _179;
        float _188 = dot(_163, _144);
        vec3 _195 = _154 + ((vec3(1.0) - _154) * pow(clamp(1.0 - (isnan(0.0) ? _188 : (isnan(_188) ? 0.0 : max(_188, 0.0))), 0.0, 1.0), 5.0));
        _211 = ((((((vec3(1.0) - _195) * (1.0 - _129)) * _150) * vec3(0.3183098733425140380859375)) + ((_195 * ((_165 / ((3.1415927410125732421875 * _171) * _171)) * ((_158 / ((_158 * _180) + _179)) * (_176 / ((_176 * _180) + _179))))) / vec3(((4.0 * _176) * _158) + 0.001000000047497451305389404296875))) * LightBuffer.u_DirLight.color) * _158;
        break;
    } while(false);
    float _283;
    do
    {
        vec3 _217 = out_var_TEXCOORD1.xyz / vec3(out_var_TEXCOORD1.w);
        float _220 = (_217.x * 0.5) + 0.5;
        float _223 = (_217.y * 0.5) + 0.5;
        vec2 _224 = vec2(_220, _223);
        float _225 = _217.z;
        bool _230;
        if (!(_225 > 1.0))
        {
            _230 = _220 < 0.0;
        }
        else
        {
            _230 = true;
        }
        bool _235;
        if (!_230)
        {
            _235 = _220 > 1.0;
        }
        else
        {
            _235 = true;
        }
        bool _240;
        if (!_235)
        {
            _240 = _223 < 0.0;
        }
        else
        {
            _240 = true;
        }
        bool _245;
        if (!_240)
        {
            _245 = _223 > 1.0;
        }
        else
        {
            _245 = true;
        }
        if (_245)
        {
            _283 = 0.0;
            break;
        }
        float _249 = 0.004999999888241291046142578125 * (1.0 - _157);
        float _250 = isnan(0.001000000047497451305389404296875) ? _249 : (isnan(_249) ? 0.001000000047497451305389404296875 : max(_249, 0.001000000047497451305389404296875));
        float _254;
        int _257;
        _254 = 0.0;
        _257 = -1;
        float _255;
        for (; _257 <= 1; _254 = _255, _257++)
        {
            _255 = _254;
            for (int _265 = -1; _265 <= 1; )
            {
                _255 += float((_225 - _250) > texture(SPIRV_Cross_Combinedg_ShadowMapg_ShadowSampler, _224 + (vec2(float(_257), float(_265)) * LightBuffer.u_ShadowTexelSize)).x);
                _265++;
                continue;
            }
        }
        _283 = _254 * 0.111111111938953399658203125;
        break;
    } while(false);
    vec3 _287;
    _287 = _211 * (1.0 - _283);
    vec3 _288;
    for (int _290 = 0; _290 < LightBuffer.u_NumPointLights; _287 = _288, _290++)
    {
        vec3 _382;
        do
        {
            vec3 _308 = LightBuffer.u_PointLights[_290].position - out_var_POSITION;
            float _309 = length(_308);
            if (_309 >= LightBuffer.u_PointLights[_290].range)
            {
                _382 = vec3(0.0);
                break;
            }
            vec3 _313 = normalize(_308);
            float _314 = _309 * _309;
            float _320 = clamp(1.0 - pow(_309 / LightBuffer.u_PointLights[_290].range, 4.0), 0.0, 1.0);
            vec3 _381;
            do
            {
                float _327 = dot(_124, _313);
                float _328 = isnan(0.0) ? _327 : (isnan(_327) ? 0.0 : max(_327, 0.0));
                if (_328 <= 0.0)
                {
                    _381 = vec3(0.0);
                    break;
                }
                vec3 _333 = normalize(_144 + _313);
                float _334 = _140 * _140;
                float _335 = _334 * _334;
                float _336 = dot(_124, _333);
                float _337 = isnan(0.0) ? _336 : (isnan(_336) ? 0.0 : max(_336, 0.0));
                float _341 = ((_337 * _337) * (_335 - 1.0)) + 1.0;
                float _345 = dot(_124, _144);
                float _346 = isnan(0.0) ? _345 : (isnan(_345) ? 0.0 : max(_345, 0.0));
                float _347 = _140 + 1.0;
                float _349 = (_347 * _347) * 0.125;
                float _350 = 1.0 - _349;
                float _358 = dot(_333, _144);
                vec3 _365 = _154 + ((vec3(1.0) - _154) * pow(clamp(1.0 - (isnan(0.0) ? _358 : (isnan(_358) ? 0.0 : max(_358, 0.0))), 0.0, 1.0), 5.0));
                _381 = ((((((vec3(1.0) - _365) * (1.0 - _129)) * _150) * vec3(0.3183098733425140380859375)) + ((_365 * ((_335 / ((3.1415927410125732421875 * _341) * _341)) * ((_328 / ((_328 * _350) + _349)) * (_346 / ((_346 * _350) + _349))))) / vec3(((4.0 * _346) * _328) + 0.001000000047497451305389404296875))) * ((LightBuffer.u_PointLights[_290].color * LightBuffer.u_PointLights[_290].intensity) * ((1.0 / (isnan(0.00999999977648258209228515625) ? _314 : (isnan(_314) ? 0.00999999977648258209228515625 : max(_314, 0.00999999977648258209228515625)))) * (_320 * _320)))) * _328;
                break;
            } while(false);
            _382 = _381;
            break;
        } while(false);
        _288 = _287 + _382;
    }
    vec3 _384;
    _384 = _287;
    vec3 _385;
    for (int _387 = 0; _387 < LightBuffer.u_NumSpotLights; _384 = _385, _387++)
    {
        vec3 _488;
        do
        {
            vec3 _409 = LightBuffer.u_SpotLights[_387].position - out_var_POSITION;
            float _410 = length(_409);
            if (_410 >= LightBuffer.u_SpotLights[_387].range)
            {
                _488 = vec3(0.0);
                break;
            }
            vec3 _414 = normalize(_409);
            float _421 = clamp((dot(_414, normalize(-LightBuffer.u_SpotLights[_387].direction)) - LightBuffer.u_SpotLights[_387].outerCutoff) / (LightBuffer.u_SpotLights[_387].innerCutoff - LightBuffer.u_SpotLights[_387].outerCutoff), 0.0, 1.0);
            if (_421 <= 0.0)
            {
                _488 = vec3(0.0);
                break;
            }
            float _427 = clamp(1.0 - (_410 / LightBuffer.u_SpotLights[_387].range), 0.0, 1.0);
            vec3 _487;
            do
            {
                float _433 = dot(_124, _414);
                float _434 = isnan(0.0) ? _433 : (isnan(_433) ? 0.0 : max(_433, 0.0));
                if (_434 <= 0.0)
                {
                    _487 = vec3(0.0);
                    break;
                }
                vec3 _439 = normalize(_144 + _414);
                float _440 = _140 * _140;
                float _441 = _440 * _440;
                float _442 = dot(_124, _439);
                float _443 = isnan(0.0) ? _442 : (isnan(_442) ? 0.0 : max(_442, 0.0));
                float _447 = ((_443 * _443) * (_441 - 1.0)) + 1.0;
                float _451 = dot(_124, _144);
                float _452 = isnan(0.0) ? _451 : (isnan(_451) ? 0.0 : max(_451, 0.0));
                float _453 = _140 + 1.0;
                float _455 = (_453 * _453) * 0.125;
                float _456 = 1.0 - _455;
                float _464 = dot(_439, _144);
                vec3 _471 = _154 + ((vec3(1.0) - _154) * pow(clamp(1.0 - (isnan(0.0) ? _464 : (isnan(_464) ? 0.0 : max(_464, 0.0))), 0.0, 1.0), 5.0));
                _487 = ((((((vec3(1.0) - _471) * (1.0 - _129)) * _150) * vec3(0.3183098733425140380859375)) + ((_471 * ((_441 / ((3.1415927410125732421875 * _447) * _447)) * ((_434 / ((_434 * _456) + _455)) * (_452 / ((_452 * _456) + _455))))) / vec3(((4.0 * _452) * _434) + 0.001000000047497451305389404296875))) * (LightBuffer.u_SpotLights[_387].color * ((_427 * _427) * _421))) * _434;
                break;
            } while(false);
            _488 = _487;
            break;
        } while(false);
        _385 = _384 + _488;
    }
    vec3 _491 = _384 + ((vec3(0.02999999932944774627685546875) * _150) * _138.x);
    out_var_SV_TARGET = vec4(pow(_491 / (_491 + vec3(1.0)), vec3(0.454545438289642333984375)), _102.w);
}

