#version 330 core
out vec4 FragColor;

in vec2 TexCoords;

uniform sampler2D bufferTex;

float near = 0.1f;
float far = 100.0f;

void main(){
    // DEPTH MAP
    //float depth = texture(bufferTex, TexCoords).r;
    //float z  = depth * 2.0f - 1.0f;
    //float linearDepth = (2.0f * near * far) / (depth * (far - near) - (far + near));
	//float factor = (near + linearDepth) / (near - far);

    //FragColor = vec4(vec3(1 - factor),1.0f);
    FragColor = texture(bufferTex,TexCoords);
}