#pragma once
#include <vector>
#include "VAO.h"
#include "EBO.h"
#include "Camera.h"

class Mesh {
public:
	VAO vao;
	GLuint indicesCount;
	unsigned int instanceVBO;
	unsigned int instanceCount = 0;

	Mesh(std::vector<GLfloat>& vertices, std::vector<GLuint>& indices);

	void Draw();

	void setupInstancing(std::vector<glm::mat4>& matrices);

	void UpdateInstanceMatrix(int index, glm::mat4& newMatrix);

	void DrawInstanced();
};