#pragma once
#include "Node.h"
#include <vector>

class InstancedNode : public Node
{
public:
	std::vector<glm::mat4> instanceMatrices;
	InstancedNode(Mesh* mesh, Texture* texture, std::vector<glm::mat4>& instanceData);

	void setInstanceTransform(int index, glm::mat4 newTransform);

	glm::mat4 getInstanceTransform(int index);

	void draw(shaderClass& shader) override;
};
