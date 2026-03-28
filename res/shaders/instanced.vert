#version 330 core

layout(location = 0) in vec3 aPos;
layout(location = 1) in vec3 aNormal;
layout(location = 2) in vec2 aTex;
layout(location = 3) in mat4 aInstanceMatrix;

out vec3 crntPos;
out vec3 Normal;
out vec2 texCoord;

uniform mat4 camMatrix;
uniform mat4 groupMatrix;

void main()
{
	mat4 totalModel = groupMatrix * aInstanceMatrix;
    
    crntPos = vec3(totalModel * vec4(aPos, 1.0f));
    Normal = mat3(transpose(inverse(totalModel))) * aNormal;
    texCoord = aTex;

    gl_Position = camMatrix * totalModel * vec4(aPos, 1.0);
}