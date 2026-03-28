#include "InstancedNode.h"

InstancedNode::InstancedNode(Mesh* m, Texture* t, std::vector<glm::mat4>& instanceData)
    : Node(m, t)
{
    this->instanceMatrices = instanceData; 
    if (mesh != nullptr)
    {
        mesh->setupInstancing(this->instanceMatrices);
    }
}

void InstancedNode::setInstanceTransform(int index, glm::mat4 newTransform)
{
    if (index < 0 || index >= instanceMatrices.size()) return;

    instanceMatrices[index] = newTransform;

    if (mesh != nullptr)
    {
        mesh->UpdateInstanceMatrix(index, newTransform);
    }
}

glm::mat4 InstancedNode::getInstanceTransform(int index)
{
    if (index < 0 || index >= instanceMatrices.size()) return glm::mat4(1.0f);
    return instanceMatrices[index];
}

void InstancedNode::draw(shaderClass& shader)
{
    if (mesh != nullptr)
    {
        if (texture != nullptr) texture->Bind();
        glUniformMatrix4fv(glGetUniformLocation(shader.ID, "groupMatrix"), 1, GL_FALSE, glm::value_ptr(globalTransform));
        glUniform4f(glGetUniformLocation(shader.ID, "objectColor"), color.r, color.g, color.b, color.a);
        mesh->DrawInstanced();
    }
    for (Node* child : children)
    {
        child->draw(shader);
    }
}