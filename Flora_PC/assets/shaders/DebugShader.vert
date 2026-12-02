#version 330

layout(std140) uniform type_TransformBuffer
{
    layout(row_major) mat4 u_ViewProj;
} TransformBuffer;

layout(location = 0) in vec3 in_var_POSITION;
layout(location = 1) in vec3 in_var_COLOR;
out vec3 out_var_COLOR;

mat4 spvWorkaroundRowMajor(mat4 wrap) { return wrap; }

void main()
{
    gl_Position = vec4(in_var_POSITION, 1.0) * spvWorkaroundRowMajor(TransformBuffer.u_ViewProj);
    out_var_COLOR = in_var_COLOR;
    gl_Position.z = 2.0 * gl_Position.z - gl_Position.w;
}

