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

layout(std140) uniform type_TransformBuffer
{
    layout(row_major) mat4 u_MVP;
    layout(row_major) mat4 u_Model;
} TransformBuffer;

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

layout(location = 0) in vec3 in_var_POSITION;
layout(location = 1) in vec3 in_var_NORMAL;
layout(location = 2) in vec2 in_var_TEXCOORD;
layout(location = 3) in vec3 in_var_TANGENT;
out vec3 out_var_POSITION;
out vec3 out_var_NORMAL;
out vec2 out_var_TEXCOORD;
out vec3 out_var_TANGENT;
out vec3 out_var_BITANGENT;
out vec4 out_var_TEXCOORD1;

mat4 spvWorkaroundRowMajor(mat4 wrap) { return wrap; }

void main()
{
    vec4 _56 = vec4(in_var_POSITION, 1.0);
    vec4 _60 = _56 * spvWorkaroundRowMajor(TransformBuffer.u_Model);
    mat3 _68 = mat3(spvWorkaroundRowMajor(TransformBuffer.u_Model)[0].xyz, spvWorkaroundRowMajor(TransformBuffer.u_Model)[1].xyz, spvWorkaroundRowMajor(TransformBuffer.u_Model)[2].xyz);
    vec3 _70 = normalize(in_var_NORMAL * _68);
    vec3 _72 = normalize(in_var_TANGENT * _68);
    vec3 _76 = normalize(_72 - (_70 * dot(_72, _70)));
    gl_Position = _56 * spvWorkaroundRowMajor(TransformBuffer.u_MVP);
    out_var_POSITION = _60.xyz;
    out_var_NORMAL = _70;
    out_var_TEXCOORD = in_var_TEXCOORD;
    out_var_TANGENT = _76;
    out_var_BITANGENT = cross(_70, _76);
    out_var_TEXCOORD1 = vec4(_60.xyz, 1.0) * spvWorkaroundRowMajor(LightBuffer.u_LightSpaceMatrix);
    gl_Position.z = 2.0 * gl_Position.z - gl_Position.w;
}

