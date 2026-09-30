#version 330

in vec3 in_var_COLOR;
layout(location = 0) out vec4 out_var_SV_TARGET;

void main()
{
    out_var_SV_TARGET = vec4(in_var_COLOR, 1.0);
}

