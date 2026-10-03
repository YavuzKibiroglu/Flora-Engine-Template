#version 330

uniform sampler2D SPIRV_Cross_Combinedg_Textureg_Sampler;

in vec3 out_var_COLOR;
in vec2 out_var_TEXCOORD;
layout(location = 0) out vec4 out_var_SV_TARGET;

void main()
{
    out_var_SV_TARGET = texture(SPIRV_Cross_Combinedg_Textureg_Sampler, out_var_TEXCOORD) * vec4(out_var_COLOR, 1.0);
}

