#version 330

layout(std140) uniform type_TransformBuffer
{
    layout(row_major) mat4 u_MVP;
} TransformBuffer;

layout(location = 0) in vec3 in_var_POSITION;
layout(location = 1) in vec3 in_var_COLOR;
layout(location = 2) in vec2 in_var_TEXCOORD;
out vec3 out_var_COLOR;
out vec2 out_var_TEXCOORD;

mat4 spvWorkaroundRowMajor(mat4 wrap) { return wrap; }

void main()
{
    gl_Position = vec4(in_var_POSITION, 1.0) * spvWorkaroundRowMajor(TransformBuffer.u_MVP);
    out_var_COLOR = in_var_COLOR;
    out_var_TEXCOORD = in_var_TEXCOORD;
    gl_Position.z = 2.0 * gl_Position.z - gl_Position.w;
}

