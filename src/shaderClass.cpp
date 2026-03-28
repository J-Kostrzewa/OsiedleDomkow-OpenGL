#include "shaderClass.h"

#include <stdexcept>

std::string get_file_contents(const char* filename)
{
	std::FILE* fp = std::fopen(filename, "rb");
	if (fp)
	{
		std::string contents;
		std::fseek(fp, 0, SEEK_END);
		contents.resize(std::ftell(fp));
		std::rewind(fp);
		std::fread(&contents[0], 1, contents.size(), fp);
		std::fclose(fp);
		return contents;
	}
	throw std::runtime_error(std::string("Nie mozna otworzyc pliku") + filename);
}

shaderClass::shaderClass(const char* vertexPath, const char* fragmentPath)
{
	std::string vertexString   = get_file_contents(vertexPath);
	std::string fragmentString = get_file_contents(fragmentPath);

	const char* vertexCode     = vertexString.c_str();
	const char* fragmentCode   = fragmentString.c_str();

	GLuint vertex, fragment;
	vertex = glCreateShader(GL_VERTEX_SHADER);
	glShaderSource(vertex, 1, &vertexCode, nullptr);
	glCompileShader(vertex);

	fragment = glCreateShader(GL_FRAGMENT_SHADER);
	glShaderSource(fragment, 1, &fragmentCode, nullptr);
	glCompileShader(fragment);

	ID = glCreateProgram();
	glAttachShader(ID, vertex);
	glAttachShader(ID, fragment);

	glLinkProgram(ID);

	glDeleteShader(vertex);
	glDeleteShader(fragment);
}

void shaderClass::Activate()
{
	glUseProgram(ID);
}

void shaderClass::Delete()
{
	glDeleteProgram(ID);
}
