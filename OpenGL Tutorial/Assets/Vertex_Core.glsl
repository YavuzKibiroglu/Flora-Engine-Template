#version 330 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aColor;
layout (location = 2) in vec2 aTexCoord;

out vec3 color;
out vec2 TexCoord;

uniform mat4 transform;


void main(){

	gl_Position = vec4(aPos.x, aPos.y, aPos.z, 1.0);

	/*
	if(aPos.x < 0.0){
		color = vec4(1.0,0.0,0.0,1.0);
	}
	else if(aPos.x == 0){
		color = vec4(0.0,1.0,0.0,1.0);
	}
	else{
		color = vec4(0.0,0.0,1.0,1.0);
	}
	*/

	color = aColor;
	TexCoord = aTexCoord;

}