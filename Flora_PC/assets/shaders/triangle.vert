#version 330

layout(std140) uniform type_TransformBuffer
{
    layout(row_major) mat4 u_MVP;
    layout(row_major) mat4 u_Model;
} TransformBuffer;

layout(location = 0) in vec3 in_var_POSITION;
layout(location = 1) in vec3 in_var_NORMAL;
layout(location = 2) in vec2 in_var_TEXCOORD;
out vec3 out_var_POSITION;
out vec3 out_var_NORMAL;
out vec2 out_var_TEXCOORD;

mat4 spvWorkaroundRowMajor(mat4 wrap) { return wrap; }

void main()
{
    vec4 _40 = vec4(in_var_POSITION, 1.0);
    gl_Position = _40 * spvWorkaroundRowMajor(TransformBuffer.u_MVP);
    out_var_POSITION = (_40 * spvWorkaroundRowMajor(TransformBuffer.u_Model)).xyz;
    out_var_NORMAL = normalize(in_var_NORMAL * mat3(spvWorkaroundRowMajor(TransformBuffer.u_Model)[0].xyz, spvWorkaroundRowMajor(TransformBuffer.u_Model)[1].xyz, spvWorkaroundRowMajor(TransformBuffer.u_Model)[2].xyz));
    out_var_TEXCOORD = in_var_TEXCOORD;
    gl_Position.z = 2.0 * gl_Position.z - gl_Position.w;
}

