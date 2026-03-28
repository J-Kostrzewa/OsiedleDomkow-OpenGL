#pragma once
#include "Node.h"
#include <glm/glm.hpp>

//Struktury oœwietlenia
struct DirLightParams {
    bool enabled = true;
    bool cubeEnabled = true;
    glm::vec3 direction = glm::vec3(0.0f, -1.0f, 0.0f);
    glm::vec3 color = glm::vec3(0.5f, 0.5f, 0.5f);
};

struct PointLightParams {
    bool enabled = true;
    bool cubeEnabled = true;
    glm::vec3 position = glm::vec3(0.0f);
    glm::vec3 color = glm::vec3(1.0f, 0.0f, 0.0f);
    float speed = 0.5f;
};

struct SpotLightParams {
    bool enabled = true;
    bool cubeEnabled = true;
    glm::vec3 position;
    glm::vec3 direction;
    glm::vec3 color;
    float cutOff = 12.5f;
    float outerCutOff = cutOff * 1.4f;
};

class DirLightNode : public Node
{
public:
    DirLightParams* lightParams;
    DirLightNode(DirLightParams* params) : Node(nullptr, nullptr)
    {
        lightParams = params;
    }

    void updateGlobalTransform(const glm::mat4 parentGlobalTransform, bool dirty) override
    {
        Node::updateGlobalTransform(parentGlobalTransform, dirty);
        if (lightParams != nullptr)
        {
            //Obliczanie kierunku na podstawie rotacji wêz³a
            glm::vec3 localDirection = glm::vec3(0.0f, -1.0f, 0.0f);
            lightParams->direction = glm::normalize(glm::mat3(globalTransform) * localDirection);
        }
    }
};

class PointLightNode : public Node
{
public:
    PointLightParams* lightParams;
    PointLightNode(PointLightParams* params) : Node(nullptr, nullptr)
    {
        lightParams = params;
    }

    //Aktualizacja
    void updateGlobalTransform(const glm::mat4 parentGlobalTransform, bool dirty) override
    {
        Node::updateGlobalTransform(parentGlobalTransform, dirty);

        if (lightParams != nullptr)
        {
			lightParams->position = glm::vec3(globalTransform[3]); //aktualizacja samej pozycji œwiat³a
		}
	}
};

class SpotLightNode : public Node
{
public:
    SpotLightParams* lightParams;
    SpotLightNode(SpotLightParams* params) : Node(nullptr, nullptr)
    {
        lightParams = params;
    }
    //Aktualizacja
    void updateGlobalTransform(const glm::mat4 parentGlobalTransform, bool dirty) override
    {
        Node::updateGlobalTransform(parentGlobalTransform, dirty);
        if (lightParams != nullptr)
        {
            lightParams->position = glm::vec3(globalTransform[3]); //aktualizacja samej pozycji œwiat³a
			//Obliczanie kierunku na podstawie rotacji wêz³a
            glm::vec3 localDirection = glm::vec3(0.0f, -1.0f, 0.0f);
            lightParams->direction = glm::normalize(glm::mat3(globalTransform) * localDirection); 
        }
    }
};