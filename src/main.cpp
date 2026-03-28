#include <iostream>
#include <vector>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include "imgui.h"
#include "imgui_impl/imgui_impl_glfw.h"
#include "imgui_impl/imgui_impl_opengl3.h"

#include "shaderClass.h"
#include "Camera.h"
#include "Node.h"
#include "Geometry.h"
#include "InstancedNode.h"
#include "LightNode.h"

//Funkcja pomocnicza 
glm::mat4 CreateTransform(glm::vec3 pos, glm::vec3 rot, glm::vec3 scale) {
    glm::mat4 m = glm::mat4(1.0f);
    m = glm::translate(m, pos);
    m = glm::rotate(m, glm::radians(rot.x), glm::vec3(1.0f, 0.0f, 0.0f));
    m = glm::rotate(m, glm::radians(rot.y), glm::vec3(0.0f, 1.0f, 0.0f));
    m = glm::rotate(m, glm::radians(rot.z), glm::vec3(0.0f, 0.0f, 1.0f));
    m = glm::scale(m, scale);
    return m;
}

// Funkcja przesy³aj¹ca uniformy do shadera
void UpdateShaderLights(shaderClass& shader, DirLightParams& dl, PointLightParams& pl, SpotLightParams& sl1, SpotLightParams& sl2, glm::vec3 viewPos) {
    shader.Activate();
    glUniform3fv(glGetUniformLocation(shader.ID, "viewPos"), 1, glm::value_ptr(viewPos));

    // Directional
    glUniform1i(glGetUniformLocation(shader.ID, "dirLight.enabled"), dl.enabled);
    glUniform3fv(glGetUniformLocation(shader.ID, "dirLight.direction"), 1, glm::value_ptr(dl.direction));
    glUniform3fv(glGetUniformLocation(shader.ID, "dirLight.color"), 1, glm::value_ptr(dl.color));

    // Point
    glUniform1i(glGetUniformLocation(shader.ID, "pointLight.enabled"), pl.enabled);
    glUniform3fv(glGetUniformLocation(shader.ID, "pointLight.position"), 1, glm::value_ptr(pl.position));
    glUniform3fv(glGetUniformLocation(shader.ID, "pointLight.color"), 1, glm::value_ptr(pl.color));
    glUniform1f(glGetUniformLocation(shader.ID, "pointLight.constant"), 1.0f);
    glUniform1f(glGetUniformLocation(shader.ID, "pointLight.linear"), 0.09f);
    glUniform1f(glGetUniformLocation(shader.ID, "pointLight.quadratic"), 0.032f);

    // Spot 1
    glUniform1i(glGetUniformLocation(shader.ID, "spotLight1.enabled"), sl1.enabled);
    glUniform3fv(glGetUniformLocation(shader.ID, "spotLight1.position"), 1, glm::value_ptr(sl1.position));
    glUniform3fv(glGetUniformLocation(shader.ID, "spotLight1.direction"), 1, glm::value_ptr(sl1.direction));
    glUniform3fv(glGetUniformLocation(shader.ID, "spotLight1.color"), 1, glm::value_ptr(sl1.color));
    glUniform1f(glGetUniformLocation(shader.ID, "spotLight1.cutOff"), glm::cos(glm::radians(sl1.cutOff)));
    glUniform1f(glGetUniformLocation(shader.ID, "spotLight1.outerCutOff"), glm::cos(glm::radians(sl1.cutOff * 1.4f)));

    // Spot 2
    glUniform1i(glGetUniformLocation(shader.ID, "spotLight2.enabled"), sl2.enabled);
    glUniform3fv(glGetUniformLocation(shader.ID, "spotLight2.position"), 1, glm::value_ptr(sl2.position));
    glUniform3fv(glGetUniformLocation(shader.ID, "spotLight2.direction"), 1, glm::value_ptr(sl2.direction));
    glUniform3fv(glGetUniformLocation(shader.ID, "spotLight2.color"), 1, glm::value_ptr(sl2.color));
    glUniform1f(glGetUniformLocation(shader.ID, "spotLight2.cutOff"), glm::cos(glm::radians(sl2.cutOff)));
    glUniform1f(glGetUniformLocation(shader.ID, "spotLight2.outerCutOff"), glm::cos(glm::radians(sl2.cutOff * 1.4f)));
}

void VisualizeLightSources(shaderClass& shader, Mesh* mesh, Mesh* rayMesh, Camera& camera,
    DirLightNode* dlNode, PointLightNode* plNode,
    SpotLightNode* sl1Node, SpotLightNode* sl2Node)
{
    shader.Activate();
    camera.Matrix(45.0f, 0.1f, 1000.0f, shader, "camMatrix");

    // 1. Point Light
    if (plNode->lightParams->enabled && plNode->lightParams->cubeEnabled) {
        glm::mat4 model = plNode->globalTransform;
        model = glm::scale(model, glm::vec3(0.5f));
        glUniformMatrix4fv(glGetUniformLocation(shader.ID, "model"), 1, GL_FALSE, glm::value_ptr(model));
        glUniform3fv(glGetUniformLocation(shader.ID, "lightColor"), 1, glm::value_ptr(plNode->lightParams->color));
        mesh->Draw();
    }

    // 2. Spot Light 1
    if (sl1Node->lightParams->enabled && sl1Node->lightParams->cubeEnabled) {
        glm::mat4 model = sl1Node->globalTransform;
        model = glm::scale(model, glm::vec3(0.5f));
        glUniformMatrix4fv(glGetUniformLocation(shader.ID, "model"), 1, GL_FALSE, glm::value_ptr(model));
        glUniform3fv(glGetUniformLocation(shader.ID, "lightColor"), 1, glm::value_ptr(sl1Node->lightParams->color));
        mesh->Draw();
    }

    // 3. Spot Light 2
    if (sl2Node->lightParams->enabled && sl2Node->lightParams->cubeEnabled) {
        glm::mat4 model = sl2Node->globalTransform;
        model = glm::scale(model, glm::vec3(0.5f));
        glUniformMatrix4fv(glGetUniformLocation(shader.ID, "model"), 1, GL_FALSE, glm::value_ptr(model));
        glUniform3fv(glGetUniformLocation(shader.ID, "lightColor"), 1, glm::value_ptr(sl2Node->lightParams->color));
        mesh->Draw();
    }

    // 4. Directional Light 
    if (dlNode->lightParams->enabled && dlNode->lightParams->cubeEnabled) {
        glm::mat4 model = dlNode->globalTransform;

        glUniformMatrix4fv(glGetUniformLocation(shader.ID, "model"), 1, GL_FALSE, glm::value_ptr(model));
        glUniform3fv(glGetUniformLocation(shader.ID, "lightColor"), 1, glm::value_ptr(dlNode->lightParams->color));
        rayMesh->Draw();
    }
}

int main()
{
    // Inicjalizacja GLFW
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWmonitor* primaryMonitor = glfwGetPrimaryMonitor();
    const GLFWvidmode* mode = glfwGetVideoMode(primaryMonitor);
    GLFWwindow* window = glfwCreateWindow(mode->width, mode->height, "Osiedle z Oswietleniem", primaryMonitor, NULL);
    if (window == NULL) { glfwTerminate(); return -1; }
    glfwMakeContextCurrent(window);

    int w, h;
    glfwGetFramebufferSize(window, &w, &h);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) return -1;
    glViewport(0, 0, w, h);

    // IMGUI
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO(); (void)io;
    io.ConfigFlags |= ImGuiConfigFlags_NoMouseCursorChange;
    ImGui::StyleColorsDark();
    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init("#version 330");

    //Zmienne do transformacji
	//Caly graf sceny
    glm::vec3 rootPos = glm::vec3(0.0f);
    glm::vec3 rootRot = glm::vec3(0.0f);
    glm::vec3 rootScale = glm::vec3(1.0f);

	int selectedIndex = 0; // Indeks wybranej instancji
	int editMode = 0; // 0 - edytuj ca³y domek, 1 - edytuj tylko dach

	//Pojedyncza instancja
    glm::vec3 instPos = glm::vec3(0.0f);
    glm::vec3 instRot = glm::vec3(0.0f);
    glm::vec3 instScale = glm::vec3(1.0f);

    //Zasoby
	shaderClass basicShader("res/shaders/basic.vert", "res/shaders/basic.frag"); // Shader do renderowania ziemi
	shaderClass instanceShader("res/shaders/instanced.vert", "res/shaders/basic.frag"); // Shader do renderowania instancji
	shaderClass lightShader("res/shaders/light.vert", "res/shaders/light.frag"); // Shader do wizualizacji swiate³

    Mesh* wallMesh = Geometry::CreateWalls();
    Mesh* roofMesh = Geometry::CreateRoof();
    Mesh* groundMesh = Geometry::CreateGround(1000.0f, 1000.0f);
    Mesh* lightCubeMesh = Geometry::CreateLightCube();
	Mesh* rayMesh = Geometry::CreateRay();

    Texture wallTexture("res/textures/str_stonebrk1.png", "diffuse", 0, GL_RGBA, GL_UNSIGNED_BYTE);
    wallTexture.texUnit(instanceShader, "tex0", 0);
    Texture roofTexture("res/textures/brick.png", "diffuse", 0, GL_RGBA, GL_UNSIGNED_BYTE);
    roofTexture.texUnit(instanceShader, "tex0", 0);
    Texture groundTexture("res/textures/ground2.png", "diffuse", 0, GL_RGBA, GL_UNSIGNED_BYTE);
    groundTexture.texUnit(basicShader, "tex0", 0);

	// Generowanie pozycji instancji
    int gridSize = 200;
	std::vector<glm::mat4> instancePositions; // Macierze transformacji instancji
	std::vector<glm::mat4> initialTransforms; // Macierze pocz¹tkowe do resetu

    instancePositions.reserve(gridSize * gridSize);
    initialTransforms.reserve(gridSize * gridSize);

	float spacing = 3.0f; // Odleg³oœæ miêdzy domkami
	float offset = gridSize * spacing / 2.0f; // Offset do centrowania osiedla

    for (int x = 0; x < gridSize; x++)
    {
        for (int z = 0; z < gridSize; z++)
        {
            glm::mat4 model = glm::mat4(1.0f);
            float posX = (x * spacing) - offset;
            float posZ = (z * spacing) - offset;

            model = glm::translate(model, glm::vec3(posX, 0.0f, posZ));

            instancePositions.push_back(model);
            initialTransforms.push_back(model); 
        }
    }

    //parametry swiatel
    DirLightParams dirLight;
    PointLightParams pointLight;
    pointLight.position = glm::vec3(0.0f, 0.0f, 1.5f);

    SpotLightParams spot1;
    spot1.position = glm::vec3(-5.0f, 3.0f, -5.0f);
    spot1.direction = glm::vec3(0.0f, -1.0f, 0.0f);
    spot1.color = glm::vec3(0.0f, 1.0f, 0.0f);

    SpotLightParams spot2;
    spot2.position = glm::vec3(5.0f, 3.0f, 5.0f);
    spot2.direction = glm::vec3(0.0f, -1.0f, 0.0f);
    spot2.color = glm::vec3(0.0f, 0.0f, 1.0f);

    //Graf sceny
    Node* root = new Node();

    Node* groundNode = new Node(groundMesh, &groundTexture);
    groundNode->position = glm::vec3(0.0f, -0.29f, 0.0f);

    InstancedNode* estateWallsNode = new InstancedNode(wallMesh, &wallTexture, instancePositions);
    estateWallsNode->position = glm::vec3(0.0f, 0.0f, 0.0f);

    InstancedNode* estateRoofsNode = new InstancedNode(roofMesh, &roofTexture, instancePositions);
    estateRoofsNode->position = glm::vec3(0.0f, 0.3f, 0.0f);

    estateWallsNode->addChild(estateRoofsNode);
    root->addChild(groundNode);
    root->addChild(estateWallsNode);

	DirLightNode* dirLightNode = new DirLightNode(&dirLight);
	dirLightNode->position = glm::vec3(0.0f, 20.0f, 0.0f);
	dirLightNode->rotation = glm::vec3(45.0f, 45.0f, 0.0f);
	root->addChild(dirLightNode);

	PointLightNode* pointLightNode = new PointLightNode(&pointLight);
	root->addChild(pointLightNode);

	SpotLightNode* spotLightNode1 = new SpotLightNode(&spot1);
	spotLightNode1->position = spot1.position;
	root->addChild(spotLightNode1);

	SpotLightNode* spotLightNode2 = new SpotLightNode(&spot2);
	spotLightNode2->position = spot2.position;
	root->addChild(spotLightNode2);

    Camera camera(w, h, glm::vec3(0.0f, 2.0f, 5.0f));

    float prevTime = 0.0f;

    while (!glfwWindowShouldClose(window))
    {
        float crntTime = static_cast<float>(glfwGetTime());
        float deltaTime = crntTime - prevTime;
        prevTime = crntTime;

        // Animacja œwiat³a punktowego
        if (pointLight.enabled) {
            pointLightNode->position.x = sin(crntTime * pointLight.speed) * 10.0f;
        }

        glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        //GUI
        ImGui::Begin("Panel Sterowania");

		//Oswietlenie
        if (ImGui::CollapsingHeader("Ustawienia Swiatla"))
        {
			//Swiatlo Kierunkowe
            if (ImGui::TreeNode("Swiatlo Kierunkowe (Slonce)")) {
                ImGui::Checkbox("Wlacz##Dir", &dirLightNode->lightParams->enabled);
                ImGui::Checkbox("Wlacz Promien##Dir", &dirLightNode->lightParams->cubeEnabled);
                ImGui::ColorEdit3("Kolor##Dir", (float*)&dirLightNode->lightParams->color);
                ImGui::DragFloat3("Kierunek##Dir", (float*)&dirLightNode->rotation, 0.1f);
                ImGui::TreePop();
            }
			//Swiatlo Punktowe
            if (ImGui::TreeNode("Swiatlo Punktowe (Latajace)")) {
                ImGui::Checkbox("Wlacz##Point", &pointLightNode->lightParams->enabled);
                ImGui::Checkbox("Wlacz Kostke##Dir", &pointLightNode->lightParams->cubeEnabled);
                ImGui::ColorEdit3("Kolor##Point", (float*)&pointLightNode->lightParams->color);
                ImGui::DragFloat("Predkosc", &pointLightNode->lightParams->speed, 0.1f);
                ImGui::DragFloat3("Pozycja##S1", (float*)&pointLightNode->position, 0.1f);
                ImGui::Text("Poz: %.1f, %.1f, %.1f", &pointLightNode->lightParams->position.x, &pointLightNode->lightParams->position.y, &pointLightNode->lightParams->position.z);
                ImGui::TreePop();
            }
			//Reflektory
            if (ImGui::TreeNode("Reflektor 1 (Zielony)")) {
                ImGui::Checkbox("Wlacz##S1", &spotLightNode1->lightParams->enabled);
                ImGui::Checkbox("Wlacz Kostke##Dir", &spotLightNode1->lightParams->cubeEnabled);
                ImGui::ColorEdit3("Kolor##S1", (float*)&spotLightNode1->lightParams->color);
                ImGui::DragFloat3("Pozycja##S1", (float*)&spotLightNode1->position, 0.1f);
                ImGui::DragFloat3("Kierunek##S1", (float*)&spotLightNode1->rotation, 0.1f);
                ImGui::SliderFloat("Kat", &spotLightNode1->lightParams->cutOff, 5.0f, 90.0f);
                ImGui::TreePop();
            }

            if (ImGui::TreeNode("Reflektor 2 (Niebieski)")) {
                ImGui::Checkbox("Wlacz##S2", &spotLightNode2->lightParams->enabled);
                ImGui::Checkbox("Wlacz Kostke##Dir", &spotLightNode2->lightParams->cubeEnabled);
                ImGui::ColorEdit3("Kolor##S2", (float*)&spotLightNode2->lightParams->color);
                ImGui::DragFloat3("Pozycja##S2", (float*)&spotLightNode2->position, 0.1f);
                ImGui::DragFloat3("Kierunek##S2", (float*)&spotLightNode2->rotation, 0.1f);
                ImGui::SliderFloat("Kat##S2", &spotLightNode2->lightParams->cutOff, 5.0f, 90.0f);
                ImGui::TreePop();
            }
        }

		//Transformacje
		//Caly graf sceny
        if (ImGui::CollapsingHeader("Globalne Ustawienia (Root)"))
        {
            ImGui::Text("Transformacja calego grafu sceny");
            ImGui::DragFloat3("Poz. Osiedla", (float*)&rootPos, 0.1f);
            ImGui::DragFloat3("Rot. Osiedla", (float*)&rootRot, 1.0f);
            ImGui::DragFloat3("Skala Osiedla", (float*)&rootScale, 0.1f);

            root->position = rootPos;
            root->rotation = rootRot;
            root->scale = rootScale;
        }
		//Pojedyncza instancja
        if (ImGui::CollapsingHeader("Edytor Pojedynczej Instancji"))
        {
            ImGui::Text("Wybierz indeks (0 - %d)", (gridSize * gridSize) - 1);
            if (ImGui::InputInt("ID Instancji", &selectedIndex)) {
                if (selectedIndex < 0) selectedIndex = 0;
                if (selectedIndex >= gridSize * gridSize) selectedIndex = (gridSize * gridSize) - 1;
            }

            ImGui::RadioButton("Edytuj Caly Domek (Sciana + Dach)", &editMode, 0);
            ImGui::RadioButton("Edytuj Tylko Dach", &editMode, 1);
            ImGui::Separator();

            ImGui::DragFloat3("Pozycja##Inst", (float*)&instPos, 0.1f);
            ImGui::DragFloat3("Rotacja##Inst", (float*)&instRot, 1.0f);
            ImGui::DragFloat3("Skala##Inst", (float*)&instScale, 0.05f);

            if (ImGui::Button("Zastosuj Transformacje"))
            {
                glm::mat4 localOffset = CreateTransform(instPos, instRot, instScale);
                glm::mat4 baseTransform = initialTransforms[selectedIndex];
                glm::mat4 finalMatrix = baseTransform * localOffset;

                if (editMode == 0)
                {
                    estateWallsNode->setInstanceTransform(selectedIndex, finalMatrix);
                    estateRoofsNode->setInstanceTransform(selectedIndex, finalMatrix);
                }
                else
                {
                    estateRoofsNode->setInstanceTransform(selectedIndex, finalMatrix);
                }
            }
            if (ImGui::Button("Resetuj Instancje do pozycji pocz¹tkowej")) {
                instPos = glm::vec3(0.0f);
                instRot = glm::vec3(0.0f);
                instScale = glm::vec3(1.0f);

                glm::mat4 baseTransform = initialTransforms[selectedIndex];

                if (editMode == 0) {
                    estateWallsNode->setInstanceTransform(selectedIndex, baseTransform);
                    estateRoofsNode->setInstanceTransform(selectedIndex, baseTransform);
                }
                else {
                    estateRoofsNode->setInstanceTransform(selectedIndex, baseTransform);
                }
            }      
        }
        if (ImGui::Button("Wyjdz z Programu"))
        {
            glfwSetWindowShouldClose(window, true);
        }

        ImGui::Separator();
        ImGui::Text("FPS: %.1f", ImGui::GetIO().Framerate);

        ImGui::End();

        glEnable(GL_DEPTH_TEST);

		//Obs³uga kamery
        camera.Inputs(window, deltaTime);

        // Aktualizacja grafu 
        root->updateGlobalTransform(glm::mat4(1.0f), true);

        // Aktualizacja œwiate³
        UpdateShaderLights(basicShader, dirLight, pointLight, spot1, spot2, camera.Position);
        UpdateShaderLights(instanceShader, dirLight, pointLight, spot1, spot2, camera.Position);

		// Rysowanie nieinstancjonowanych obiektów
        basicShader.Activate();
        camera.Matrix(45.0f, 0.1f, 1000.0f, basicShader, "camMatrix");
        groundNode->draw(basicShader);

		// Rysowanie instancjonowanych obiektów
        instanceShader.Activate();
        camera.Matrix(45.0f, 0.1f, 1000.0f, instanceShader, "camMatrix");
        estateWallsNode->draw(instanceShader);

		//wizualizacja swiatel
        VisualizeLightSources(lightShader, lightCubeMesh, rayMesh, camera, dirLightNode, pointLightNode, spotLightNode1, spotLightNode2);

        ImGui::Render();
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    delete root;
    delete wallMesh; delete roofMesh; delete groundMesh; delete lightCubeMesh;
    instanceShader.Delete(); basicShader.Delete(); lightShader.Delete();

    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}