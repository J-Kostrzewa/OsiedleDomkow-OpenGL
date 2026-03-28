#pragma once

#include <vector>
#include <glm/glm.hpp>
#include "shaderClass.h"
#include "Mesh.h"
#include "Texture.h"

class Node
{
public:
	glm::vec3 position;
	glm::vec3 rotation;
	glm::vec3 scale;

	Node* parent;
	std::vector<Node*> children;

	glm::mat4 globalTransform;

	Mesh* mesh;
	Texture* texture;
	glm::vec4 color;

	Node(Mesh* mesh = nullptr, Texture* texture = nullptr);
	virtual ~Node();

	void addChild(Node* child);
	void removeChild(Node* child);

	virtual void updateGlobalTransform(const glm::mat4 parentGlobalTransform, bool dirty = false);

	virtual void draw(shaderClass& shader);
};

