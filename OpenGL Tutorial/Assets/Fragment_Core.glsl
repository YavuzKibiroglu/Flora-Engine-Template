#version 330 core
out vec4 FragColor;

in vec3 color;
in vec2 TexCoord;

uniform vec4 uniformColor;
uniform float visiblty;

uniform sampler2D texture1;
uniform sampler2D texture2;

void main(){

	FragColor = mix(texture(texture1,TexCoord),texture(texture2,vec2(1.0 - TexCoord.x,TexCoord.y)),visiblty) * vec4(color,1.0);
	//FragColor = texture(texture2,TexCoord) * vec4(color,1.0f);

}