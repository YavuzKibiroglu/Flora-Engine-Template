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
uniform sampler2D SPIRV_Cross_Combinedg_NormalTextureg_Sampler;

in vec3 out_var_POSITION;
in vec3 out_var_NORMAL;
in vec2 out_var_TEXCOORD;
in vec3 out_var_TANGENT;
in vec3 out_var_BITANGENT;
layout(location = 0) out vec4 out_var_SV_TARGET;

void main()
{
    vec4 _71 = texture(SPIRV_Cross_Combinedg_Textureg_Sampler, out_var_TEXCOORD);
    vec4 _78 = texture(SPIRV_Cross_Combinedg_NormalTextureg_Sampler, out_var_TEXCOORD);
    vec3 _82 = normalize((_78.xyz * 2.0) - vec3(1.0));
    vec3 _91 = normalize(((normalize(out_var_TANGENT) * _82.x) + (normalize(out_var_BITANGENT) * _82.y)) + (normalize(out_var_NORMAL) * _82.z));
    vec3 _95 = normalize(LightBuffer.u_CameraPos - out_var_POSITION);
    vec3 _104 = normalize(-LightBuffer.u_DirLight.direction);
    float _106 = dot(_91, _104);
    float _111 = dot(_91, normalize(_104 + _95));
    vec3 _123;
    _123 = ((LightBuffer.u_DirLight.color * LightBuffer.u_DirLight.ambientStrength) + (LightBuffer.u_DirLight.color * (isnan(0.0) ? _106 : (isnan(_106) ? 0.0 : max(_106, 0.0))))) + (LightBuffer.u_DirLight.color * (LightBuffer.u_SpecularStrength * pow(isnan(0.0) ? _111 : (isnan(_111) ? 0.0 : max(_111, 0.0)), LightBuffer.u_Shininess)));
    vec3 _124;
    for (int _126 = 0; _126 < LightBuffer.u_NumPointLights; _123 = _124, _126++)
    {
        vec3 _167;
        do
        {
            vec3 _144 = LightBuffer.u_PointLights[_126].position - out_var_POSITION;
            float _145 = length(_144);
            if (_145 >= LightBuffer.u_PointLights[_126].range)
            {
                _167 = vec3(0.0);
                break;
            }
            vec3 _149 = normalize(_144);
            float _152 = clamp(1.0 - (_145 / LightBuffer.u_PointLights[_126].range), 0.0, 1.0);
            float _155 = dot(_91, _149);
            float _160 = dot(_91, normalize(_149 + _95));
            _167 = ((LightBuffer.u_PointLights[_126].color * (isnan(0.0) ? _155 : (isnan(_155) ? 0.0 : max(_155, 0.0)))) + (LightBuffer.u_PointLights[_126].color * (LightBuffer.u_SpecularStrength * pow(isnan(0.0) ? _160 : (isnan(_160) ? 0.0 : max(_160, 0.0)), LightBuffer.u_Shininess)))) * ((_152 * _152) * LightBuffer.u_PointLights[_126].intensity);
            break;
        } while(false);
        _124 = _123 + _167;
    }
    vec3 _169;
    _169 = _123;
    vec3 _170;
    for (int _172 = 0; _172 < LightBuffer.u_NumSpotLights; _169 = _170, _172++)
    {
        vec3 _227;
        do
        {
            vec3 _194 = LightBuffer.u_SpotLights[_172].position - out_var_POSITION;
            float _195 = length(_194);
            if (_195 >= LightBuffer.u_SpotLights[_172].range)
            {
                _227 = vec3(0.0);
                break;
            }
            vec3 _199 = normalize(_194);
            float _206 = clamp((dot(_199, normalize(-LightBuffer.u_SpotLights[_172].direction)) - LightBuffer.u_SpotLights[_172].outerCutoff) / (LightBuffer.u_SpotLights[_172].innerCutoff - LightBuffer.u_SpotLights[_172].outerCutoff), 0.0, 1.0);
            if (_206 <= 0.0)
            {
                _227 = vec3(0.0);
                break;
            }
            float _212 = clamp(1.0 - (_195 / LightBuffer.u_SpotLights[_172].range), 0.0, 1.0);
            float _215 = dot(_91, _199);
            float _220 = dot(_91, normalize(_199 + _95));
            _227 = ((LightBuffer.u_SpotLights[_172].color * (isnan(0.0) ? _215 : (isnan(_215) ? 0.0 : max(_215, 0.0)))) + (LightBuffer.u_SpotLights[_172].color * (LightBuffer.u_SpecularStrength * pow(isnan(0.0) ? _220 : (isnan(_220) ? 0.0 : max(_220, 0.0)), LightBuffer.u_Shininess)))) * ((_212 * _212) * _206);
            break;
        } while(false);
        _170 = _169 + _227;
    }
    out_var_SV_TARGET = vec4(_169 * _71.xyz, _71.w);
}

