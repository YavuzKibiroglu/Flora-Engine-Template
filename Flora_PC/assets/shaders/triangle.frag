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
    vec3 u_CameraPos;
    float u_SpecularStrength;
    int u_NumPointLights;
    int u_NumSpotLights;
    float u_Shininess;
    float u_Pad;
} LightBuffer;

uniform sampler2D SPIRV_Cross_Combinedg_Textureg_Sampler;

in vec3 out_var_POSITION;
in vec3 out_var_NORMAL;
in vec2 out_var_TEXCOORD;
layout(location = 0) out vec4 out_var_SV_TARGET;

void main()
{
    vec4 _64 = texture(SPIRV_Cross_Combinedg_Textureg_Sampler, out_var_TEXCOORD);
    vec3 _65 = normalize(out_var_NORMAL);
    vec3 _69 = normalize(LightBuffer.u_CameraPos - out_var_POSITION);
    vec3 _78 = normalize(-LightBuffer.u_DirLight.direction);
    float _80 = dot(_65, _78);
    float _85 = dot(_65, normalize(_78 + _69));
    vec3 _97;
    _97 = ((LightBuffer.u_DirLight.color * LightBuffer.u_DirLight.ambientStrength) + (LightBuffer.u_DirLight.color * (isnan(0.0) ? _80 : (isnan(_80) ? 0.0 : max(_80, 0.0))))) + (LightBuffer.u_DirLight.color * (LightBuffer.u_SpecularStrength * pow(isnan(0.0) ? _85 : (isnan(_85) ? 0.0 : max(_85, 0.0)), LightBuffer.u_Shininess)));
    vec3 _98;
    for (int _100 = 0; _100 < LightBuffer.u_NumPointLights; _97 = _98, _100++)
    {
        vec3 _141;
        do
        {
            vec3 _118 = LightBuffer.u_PointLights[_100].position - out_var_POSITION;
            float _119 = length(_118);
            if (_119 >= LightBuffer.u_PointLights[_100].range)
            {
                _141 = vec3(0.0);
                break;
            }
            vec3 _123 = normalize(_118);
            float _126 = clamp(1.0 - (_119 / LightBuffer.u_PointLights[_100].range), 0.0, 1.0);
            float _129 = dot(_65, _123);
            float _134 = dot(_65, normalize(_123 + _69));
            _141 = ((LightBuffer.u_PointLights[_100].color * (isnan(0.0) ? _129 : (isnan(_129) ? 0.0 : max(_129, 0.0)))) + (LightBuffer.u_PointLights[_100].color * (LightBuffer.u_SpecularStrength * pow(isnan(0.0) ? _134 : (isnan(_134) ? 0.0 : max(_134, 0.0)), LightBuffer.u_Shininess)))) * ((_126 * _126) * LightBuffer.u_PointLights[_100].intensity);
            break;
        } while(false);
        _98 = _97 + _141;
    }
    vec3 _143;
    _143 = _97;
    vec3 _144;
    for (int _146 = 0; _146 < LightBuffer.u_NumSpotLights; _143 = _144, _146++)
    {
        vec3 _201;
        do
        {
            vec3 _168 = LightBuffer.u_SpotLights[_146].position - out_var_POSITION;
            float _169 = length(_168);
            if (_169 >= LightBuffer.u_SpotLights[_146].range)
            {
                _201 = vec3(0.0);
                break;
            }
            vec3 _173 = normalize(_168);
            float _180 = clamp((dot(_173, normalize(-LightBuffer.u_SpotLights[_146].direction)) - LightBuffer.u_SpotLights[_146].outerCutoff) / (LightBuffer.u_SpotLights[_146].innerCutoff - LightBuffer.u_SpotLights[_146].outerCutoff), 0.0, 1.0);
            if (_180 <= 0.0)
            {
                _201 = vec3(0.0);
                break;
            }
            float _186 = clamp(1.0 - (_169 / LightBuffer.u_SpotLights[_146].range), 0.0, 1.0);
            float _189 = dot(_65, _173);
            float _194 = dot(_65, normalize(_173 + _69));
            _201 = ((LightBuffer.u_SpotLights[_146].color * (isnan(0.0) ? _189 : (isnan(_189) ? 0.0 : max(_189, 0.0)))) + (LightBuffer.u_SpotLights[_146].color * (LightBuffer.u_SpecularStrength * pow(isnan(0.0) ? _194 : (isnan(_194) ? 0.0 : max(_194, 0.0)), LightBuffer.u_Shininess)))) * ((_186 * _186) * _180);
            break;
        } while(false);
        _144 = _143 + _201;
    }
    out_var_SV_TARGET = vec4(_143 * _64.xyz, _64.w);
}

