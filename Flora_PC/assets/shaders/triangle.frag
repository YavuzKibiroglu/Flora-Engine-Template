#version 330

layout(std140) uniform type_LightBuffer
{
    vec3 u_LightDir;
    float u_AmbientStrength;
    vec3 u_LightColor;
    float u_SpecularStrength;
    vec3 u_CameraPos;
    float u_Shininess;
} LightBuffer;

uniform sampler2D SPIRV_Cross_Combinedg_Textureg_Sampler;

in vec3 out_var_POSITION;
in vec3 out_var_NORMAL;
in vec2 out_var_TEXCOORD;
layout(location = 0) out vec4 out_var_SV_TARGET;

void main()
{
    vec4 _43 = texture(SPIRV_Cross_Combinedg_Textureg_Sampler, out_var_TEXCOORD);
    vec3 _44 = normalize(out_var_NORMAL);
    vec3 _48 = normalize(-LightBuffer.u_LightDir);
    float _54 = dot(_44, _48);
    float _63 = dot(_44, normalize(_48 + normalize(LightBuffer.u_CameraPos - out_var_POSITION)));
    out_var_SV_TARGET = vec4((((LightBuffer.u_LightColor * LightBuffer.u_AmbientStrength) + (LightBuffer.u_LightColor * (isnan(0.0) ? _54 : (isnan(_54) ? 0.0 : max(_54, 0.0))))) + (LightBuffer.u_LightColor * (LightBuffer.u_SpecularStrength * pow(isnan(0.0) ? _63 : (isnan(_63) ? 0.0 : max(_63, 0.0)), LightBuffer.u_Shininess)))) * _43.xyz, _43.w);
}

