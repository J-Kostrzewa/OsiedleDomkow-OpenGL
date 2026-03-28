#include "Mesh.h"

Mesh::Mesh(std::vector<GLfloat>& vertices, std::vector<GLuint>& indices) {
	vao.Bind();

	VBO vbo(vertices.data(), vertices.size() * sizeof(GLfloat));
	EBO ebo(indices.data(), indices.size() * sizeof(GLuint));

	// Stride = 8 * float (3 Pos, 3 Normal, 2 UV)
	GLsizei stride = 8 * sizeof(GLfloat);

	// 0: Position
	vao.LinkAttrib(vbo, 0, 3, GL_FLOAT, stride, (void*)0);
	// 1: Normal
	vao.LinkAttrib(vbo, 1, 3, GL_FLOAT, stride, (void*)(3 * sizeof(GLfloat)));
	// 2: TexCoord
	vao.LinkAttrib(vbo, 2, 2, GL_FLOAT, stride, (void*)(6 * sizeof(GLfloat)));

	vao.Unbind();
	vbo.Unbind();
	ebo.Unbind();

	indicesCount = indices.size();
}

void Mesh::Draw() {
	vao.Bind();
	glDrawElements(GL_TRIANGLES, indicesCount, GL_UNSIGNED_INT, 0);
	vao.Unbind();
}

void Mesh::setupInstancing(std::vector<glm::mat4>& matrices)
{
	instanceCount = matrices.size();

	glGenBuffers(1, &instanceVBO);
	glBindBuffer(GL_ARRAY_BUFFER, instanceVBO);
	glBufferData(GL_ARRAY_BUFFER, matrices.size() * sizeof(glm::mat4), matrices.data(), GL_DYNAMIC_DRAW);

	vao.Bind();

	std::size_t vec4Size = sizeof(glm::vec4);

	// Instance Matrix zajmuje location 3, 4, 5, 6 (bo 0,1,2 s¹ zajête)
	for (int i = 0; i < 4; i++)
	{
		glEnableVertexAttribArray(3 + i);
		glVertexAttribPointer(3 + i, 4, GL_FLOAT, GL_FALSE, sizeof(glm::mat4), (void*)(i * vec4Size));
		glVertexAttribDivisor(3 + i, 1);
	}

	vao.Unbind();
	glBindBuffer(GL_ARRAY_BUFFER, 0);
}

void Mesh::DrawInstanced() {
	vao.Bind();
	glDrawElementsInstanced(GL_TRIANGLES, indicesCount, GL_UNSIGNED_INT, 0, instanceCount);
	vao.Unbind();
}

void Mesh::UpdateInstanceMatrix(int index, glm::mat4& newMatrix)
{
	glBindBuffer(GL_ARRAY_BUFFER, instanceVBO);
	glBufferSubData(GL_ARRAY_BUFFER, index * sizeof(glm::mat4), sizeof(glm::mat4), glm::value_ptr(newMatrix));
	glBindBuffer(GL_ARRAY_BUFFER, 0);
}