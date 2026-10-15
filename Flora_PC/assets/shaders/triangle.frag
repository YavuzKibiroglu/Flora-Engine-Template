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
} LightBuffer;

uniform sampler2D SPIRV_Cross_Combinedg_Textureg_Sampler;
uniform sampler2D SPIRV_Cross_Combinedg_NormalTextureg_Sampler;
uniform sampler2D SPIRV_Cross_Combinedg_ShadowMapg_Sampler;

in vec3 out_var_POSITION;
in vec3 out_var_NORMAL;
in vec2 out_var_TEXCOORD;
in vec3 out_var_TANGENT;
in vec3 out_var_BITANGENT;
in vec4 out_var_TEXCOORD1;
layout(location = 0) out vec4 out_var_SV_TARGET;

void main()
{
    vec4 _84 = texture(SPIRV_Cross_Combinedg_Textureg_Sampler, out_var_TEXCOORD);
    vec4 _91 = texture(SPIRV_Cross_Combinedg_NormalTextureg_Sampler, out_var_TEXCOORD);
    vec3 _95 = normalize((_91.xyz * 2.0) - vec3(1.0));
    vec3 _104 = normalize(((normalize(out_var_TANGENT) * _95.x) + (normalize(out_var_BITANGENT) * _95.y)) + (normalize(out_var_NORMAL) * _95.z));
    vec3 _108 = normalize(LightBuffer.u_CameraPos - out_var_POSITION);
    vec3 _117 = normalize(-LightBuffer.u_DirLight.direction);
    float _119 = dot(_104, _117);
    float _124 = dot(_104, normalize(_117 + _108));
    float _202;
    do
    {
        vec3 _138 = out_var_TEXCOORD1.xyz / vec3(out_var_TEXCOORD1.w);
        float _141 = (_138.x * 0.5) + 0.5;
        float _144 = (_138.y * 0.5) + 0.5;
        vec2 _145 = vec2(_141, _144);
        float _146 = _138.z;
        bool _151;
        if (!(_146 > 1.0))
        {
            _151 = _141 < 0.0;
        }
        else
        {
            _151 = true;
        }
        bool _156;
        if (!_151)
        {
            _156 = _141 > 1.0;
        }
        else
        {
            _156 = true;
        }
        bool _161;
        if (!_156)
        {
            _161 = _144 < 0.0;
        }
        else
        {
            _161 = true;
        }
        bool _166;
        if (!_161)
        {
            _166 = _144 > 1.0;
        }
        else
        {
            _166 = true;
        }
        if (_166)
        {
            _202 = 0.0;
            break;
        }
        float _170 = 0.004999999888241291046142578125 * (1.0 - _119);
        float _171 = isnan(0.001000000047497451305389404296875) ? _170 : (isnan(_170) ? 0.001000000047497451305389404296875 : max(_170, 0.001000000047497451305389404296875));
        float _173;
        int _176;
        _173 = 0.0;
        _176 = -1;
        float _174;
        for (; _176 <= 1; _173 = _174, _176++)
        {
            _174 = _173;
            for (int _184 = -1; _184 <= 1; )
            {
                _174 += float((_146 - _171) > texture(SPIRV_Cross_Combinedg_ShadowMapg_Sampler, _145 + (vec2(float(_176), float(_184)) * vec2(0.00048828125))).x);
                _184++;
                continue;
            }
        }
        _202 = _173 * 0.111111111938953399658203125;
        break;
    } while(false);
    vec3 _208;
    _208 = (LightBuffer.u_DirLight.color * LightBuffer.u_DirLight.ambientStrength) + (((LightBuffer.u_DirLight.color * (isnan(0.0) ? _119 : (isnan(_119) ? 0.0 : max(_119, 0.0)))) + (LightBuffer.u_DirLight.color * (LightBuffer.u_SpecularStrength * pow(isnan(0.0) ? _124 : (isnan(_124) ? 0.0 : max(_124, 0.0)), LightBuffer.u_Shininess)))) * (1.0 - _202));
    vec3 _209;
    for (int _211 = 0; _211 < LightBuffer.u_NumPointLights; _208 = _209, _211++)
    {
        vec3 _252;
        do
        {
            vec3 _229 = LightBuffer.u_PointLights[_211].position - out_var_POSITION;
            float _230 = length(_229);
            if (_230 >= LightBuffer.u_PointLights[_211].range)
            {
                _252 = vec3(0.0);
                break;
            }
            vec3 _234 = normalize(_229);
            float _237 = clamp(1.0 - (_230 / LightBuffer.u_PointLights[_211].range), 0.0, 1.0);
            float _240 = dot(_104, _234);
            float _245 = dot(_104, normalize(_234 + _108));
            _252 = ((LightBuffer.u_PointLights[_211].color * (isnan(0.0) ? _240 : (isnan(_240) ? 0.0 : max(_240, 0.0)))) + (LightBuffer.u_PointLights[_211].color * (LightBuffer.u_SpecularStrength * pow(isnan(0.0) ? _245 : (isnan(_245) ? 0.0 : max(_245, 0.0)), LightBuffer.u_Shininess)))) * ((_237 * _237) * LightBuffer.u_PointLights[_211].intensity);
            break;
        } while(false);
        _209 = _208 + _252;
    }
    vec3 _254;
    _254 = _208;
    vec3 _255;
    for (int _257 = 0; _257 < LightBuffer.u_NumSpotLights; _254 = _255, _257++)
    {
        vec3 _312;
        do
        {
            vec3 _279 = LightBuffer.u_SpotLights[_257].position - out_var_POSITION;
            float _280 = length(_279);
            if (_280 >= LightBuffer.u_SpotLights[_257].range)
            {
                _312 = vec3(0.0);
                break;
            }
            vec3 _284 = normalize(_279);
            float _291 = clamp((dot(_284, normalize(-LightBuffer.u_SpotLights[_257].direction)) - LightBuffer.u_SpotLights[_257].outerCutoff) / (LightBuffer.u_SpotLights[_257].innerCutoff - LightBuffer.u_SpotLights[_257].outerCutoff), 0.0, 1.0);
            if (_291 <= 0.0)
            {
                _312 = vec3(0.0);
                break;
            }
            float _297 = clamp(1.0 - (_280 / LightBuffer.u_SpotLights[_257].range), 0.0, 1.0);
            float _300 = dot(_104, _284);
            float _305 = dot(_104, normalize(_284 + _108));
            _312 = ((LightBuffer.u_SpotLights[_257].color * (isnan(0.0) ? _300 : (isnan(_300) ? 0.0 : max(_300, 0.0)))) + (LightBuffer.u_SpotLights[_257].color * (LightBuffer.u_SpecularStrength * pow(isnan(0.0) ? _305 : (isnan(_305) ? 0.0 : max(_305, 0.0)), LightBuffer.u_Shininess)))) * ((_297 * _297) * _291);
            break;
        } while(false);
        _255 = _254 + _312;
    }
    out_var_SV_TARGET = vec4(_254 * _84.xyz, _84.w);
}

