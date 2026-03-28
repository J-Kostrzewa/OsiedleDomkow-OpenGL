#pragma once
#include <glad/glad.h>
#include "stb_image.h"
#include "shaderClass.h"

class Texture
{
public:
	GLuint ID;
	GLuint unit;
	Texture(const char* image, const char* texType, GLuint slot, GLenum format, GLenum pixelType);

	void texUnit(shaderClass& shader, const char* uniform, GLuint unit);
	void Bind();
	void Unbind();
	void Delete();
};