#include "Node.h"
#include <glm/gtc/matrix_transform.hpp>

Node::Node(Mesh* m, Texture* t)
{
	position = glm::vec3(0.0f);
	rotation = glm::vec3(0.0f);
	scale = glm::vec3(1.0f);
	parent = nullptr;
	globalTransform = glm::mat4(1.0f);

	mesh = m;
	texture = t;
	color = glm::vec4(1.0f);
}

Node::~Node()
{
	for (Node* child : children)
	{
		delete child;
	}
	children.clear();
}

void Node::addChild(Node* child)
{
	child->parent = this;
	children.push_back(child);
}

void Node::removeChild(Node* child)
{
	children.erase(std::remove(children.begin(), children.end(), child), children.end());
	child->parent = nullptr;
}

void Node::updateGlobalTransform(const glm::mat4 parentGlobalTransform, bool dirty)
{
	bool isDirty = dirty || (parent && parent->globalTransform != parentGlobalTransform);

	if (!isDirty)
		return;

	glm::mat4 localTransform = glm::mat4(1.0f);
	localTransform = glm::translate(localTransform, position);
	localTransform = glm::rotate(localTransform, glm::radians(rotation.x), glm::vec3(1.0f, 0.0f, 0.0f));
	localTransform = glm::rotate(localTransform, glm::radians(rotation.y), glm::vec3(0.0f, 1.0f, 0.0f));
	localTransform = glm::rotate(localTransform, glm::radians(rotation.z), glm::vec3(0.0f, 0.0f, 1.0f));
	localTransform = glm::scale(localTransform, scale);
	globalTransform = parentGlobalTransform * localTransform;
	for (Node* child : children)
	{
		child->updateGlobalTransform(globalTransform, dirty);
	}

}

void Node::draw(shaderClass& shader)
{
	if (mesh != nullptr)
	{
		if (texture != nullptr)
		{
			texture->Bind();
		}

		glUniformMatrix4fv(glGetUniformLocation(shader.ID, "model"), 1, GL_FALSE, glm::value_ptr(globalTransform));
		glUniform4f(glGetUniformLocation(shader.ID, "objectColor"), color.r, color.g, color.b, color.a);
		mesh->Draw();
	}
	for (Node* child : children)
	{
		child->draw(shader);
	}
}
