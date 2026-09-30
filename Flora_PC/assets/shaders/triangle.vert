#version 330

layout(location = 0) in vec3 in_var_POSITION;
layout(location = 1) in vec3 in_var_COLOR;
out vec3 out_var_COLOR;

void main()
{
    gl_Position = vec4(in_var_POSITION, 1.0);
    out_var_COLOR = in_var_COLOR;
    gl_Position.z = 2.0 * gl_Position.z - gl_Position.w;
}

