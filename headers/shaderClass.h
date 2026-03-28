#pragma once

#include <glad/glad.h>
#include <string>

class shaderClass
{
	public:
	GLuint ID;
	shaderClass(const char* vertexFile, const char* fragmentFile);
	void Activate();
	void Delete();
};

