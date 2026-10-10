#version 330

layout(std140) uniform type_TransformBuffer
{
    layout(row_major) mat4 u_MVP;
    layout(row_major) mat4 u_Model;
} TransformBuffer;

layout(location = 0) in vec3 in_var_POSITION;
layout(location = 1) in vec3 in_var_NORMAL;
layout(location = 2) in vec2 in_var_TEXCOORD;
layout(location = 3) in vec3 in_var_TANGENT;
out vec3 out_var_POSITION;
out vec3 out_var_NORMAL;
out vec2 out_var_TEXCOORD;
out vec3 out_var_TANGENT;
out vec3 out_var_BITANGENT;

mat4 spvWorkaroundRowMajor(mat4 wrap) { return wrap; }

void main()
{
    vec4 _44 = vec4(in_var_POSITION, 1.0);
    mat3 _56 = mat3(spvWorkaroundRowMajor(TransformBuffer.u_Model)[0].xyz, spvWorkaroundRowMajor(TransformBuffer.u_Model)[1].xyz, spvWorkaroundRowMajor(TransformBuffer.u_Model)[2].xyz);
    vec3 _58 = normalize(in_var_NORMAL * _56);
    vec3 _60 = normalize(in_var_TANGENT * _56);
    vec3 _64 = normalize(_60 - (_58 * dot(_60, _58)));
    gl_Position = _44 * spvWorkaroundRowMajor(TransformBuffer.u_MVP);
    out_var_POSITION = (_44 * spvWorkaroundRowMajor(TransformBuffer.u_Model)).xyz;
    out_var_NORMAL = _58;
    out_var_TEXCOORD = in_var_TEXCOORD;
    out_var_TANGENT = _64;
    out_var_BITANGENT = cross(_58, _64);
    gl_Position.z = 2.0 * gl_Position.z - gl_Position.w;
}

