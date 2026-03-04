#include <iostream>
#include <memory>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include "Core/Window.h"
#include "Core/Input.h"
#include "Events/EventManager.h"
#include "Renderer/Shader.h"
#include "Scene/Camera.h"
#include "Renderer/Texture.h"

using namespace ProgressEngine;

// Variáveis globais
Camera g_Camera(glm::vec3(0.0f, 2.0f, 5.0f));
float g_DeltaTime = 0.0f;
float g_LastFrame = 0.0f;
bool g_ShowDebugInfo = true;

// Estrutura para um cubo texturizado
struct TexturedCube {
    GLuint VAO;
    glm::vec3 position;
    float rotation;
    std::shared_ptr<Texture> texture;
    glm::vec4 color;

    ~TexturedCube() {
        if (VAO)
            glDeleteVertexArrays(1, &VAO);
    }
};

// Função para criar um cubo com coordenadas de textura
TexturedCube CreateTexturedCube(std::shared_ptr<Texture> texture, glm::vec3 pos, glm::vec4 color = glm::vec4(1.0f)) {
    TexturedCube cube;
    cube.position = pos;
    cube.rotation = 0.0f;
    cube.texture = texture;
    cube.color = color;

    // Vértices do cubo com posição (x,y,z), texcoord (u,v) e normal (x,y,z)
    float vertices[] = {
        // posição (x,y,z)        // texcoord  // normal (x,y,z)
        // Frente
        -0.5f, -0.5f, 0.5f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f,
        0.5f, -0.5f, 0.5f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f,
        0.5f, 0.5f, 0.5f, 1.0f, 1.0f, 0.0f, 0.0f, 1.0f,
        -0.5f, 0.5f, 0.5f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,

        // Trás
        -0.5f, -0.5f, -0.5f, 1.0f, 0.0f, 0.0f, 0.0f, -1.0f,
        0.5f, -0.5f, -0.5f, 0.0f, 0.0f, 0.0f, 0.0f, -1.0f,
        0.5f, 0.5f, -0.5f, 0.0f, 1.0f, 0.0f, 0.0f, -1.0f,
        -0.5f, 0.5f, -0.5f, 1.0f, 1.0f, 0.0f, 0.0f, -1.0f,

        // Esquerda
        -0.5f, -0.5f, -0.5f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f,
        -0.5f, -0.5f, 0.5f, 1.0f, 0.0f, -1.0f, 0.0f, 0.0f,
        -0.5f, 0.5f, 0.5f, 1.0f, 1.0f, -1.0f, 0.0f, 0.0f,
        -0.5f, 0.5f, -0.5f, 0.0f, 1.0f, -1.0f, 0.0f, 0.0f,

        // Direita
        0.5f, -0.5f, -0.5f, 1.0f, 0.0f, 1.0f, 0.0f, 0.0f,
        0.5f, -0.5f, 0.5f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f,
        0.5f, 0.5f, 0.5f, 0.0f, 1.0f, 1.0f, 0.0f, 0.0f,
        0.5f, 0.5f, -0.5f, 1.0f, 1.0f, 1.0f, 0.0f, 0.0f,

        // Topo
        -0.5f, 0.5f, -0.5f, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f,
        0.5f, 0.5f, -0.5f, 1.0f, 1.0f, 0.0f, 1.0f, 0.0f,
        0.5f, 0.5f, 0.5f, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f,
        -0.5f, 0.5f, 0.5f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f,

        // Base
        -0.5f, -0.5f, -0.5f, 0.0f, 0.0f, 0.0f, -1.0f, 0.0f,
        0.5f, -0.5f, -0.5f, 1.0f, 0.0f, 0.0f, -1.0f, 0.0f,
        0.5f, -0.5f, 0.5f, 1.0f, 1.0f, 0.0f, -1.0f, 0.0f,
        -0.5f, -0.5f, 0.5f, 0.0f, 1.0f, 0.0f, -1.0f, 0.0f
    };

    unsigned int indices[] = {
        0, 1, 2, 2, 3, 0, // Frente
        4, 5, 6, 6, 7, 4, // Trás
        8, 9, 10, 10, 11, 8, // Esquerda
        12, 13, 14, 14, 15, 12, // Direita
        16, 17, 18, 18, 19, 16, // Topo
        20, 21, 22, 22, 23, 20 // Base
    };

    GLuint VBO, EBO;
    glGenVertexArrays(1, &cube.VAO);
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);

    glBindVertexArray(cube.VAO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

    // Posição (3 floats)
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void *) 0);
    glEnableVertexAttribArray(0);

    // TexCoord (2 floats)
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void *) (3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    // Normal (3 floats)
    glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void *) (5 * sizeof(float)));
    glEnableVertexAttribArray(2);

    return cube;
}

int main() {
    std::cout << "========================================\n";
    std::cout << "  Progress Engine - Teste de Texturas\n";
    std::cout << "========================================\n";

    try {
        // 1. Configurar janela
        WindowProps props(
            "Progress Engine - Texturas PS1 Style",
            640, 480, false
        );
        props.renderMode = RenderMode::PS2_ENHANCED;
        props.maxFPS = 60;
        props.useNearestFiltering = true; // Filtro pixelado PS1

        Window window(props);

        // 2. Inicializar Input
        Input::GetInstance().Initialize(window.GetNativeWindow());
        Input::GetInstance().SetCursorMode(GLFW_CURSOR_DISABLED);

        // 3. Configurar câmera
        g_Camera.SetAspectRatio(640.0f / 480.0f);
        g_Camera.SetMovementSpeed(3.0f);

        // 4. Carregar shader texturizado
        Shader shader("shaders/basic.vert", "shaders/basic.frag");

        // 5. CRIAR E CARREGAR TEXTURAS
        std::cout << "\n--- Carregando Texturas ---\n";

        // Textura brick.jpg (colocar em assets/textures/)
        auto brickTex = TextureUtils::LoadPS1Texture("assets/textures/brick.jpg");

        // Textura checkerboard (gerada proceduralmente)
        auto checkerTex = TextureUtils::CreateCheckerboard(64, 8);

        // Textura colorida
        auto redTex = TextureUtils::CreateColorTexture(64, 64, glm::vec4(1.0f, 0.0f, 0.0f, 1.0f));
        auto blueTex = TextureUtils::CreateColorTexture(64, 64, glm::vec4(0.0f, 0.0f, 1.0f, 1.0f));
        auto greenTex = TextureUtils::CreateColorTexture(64, 64, glm::vec4(0.0f, 1.0f, 0.0f, 1.0f));

        // 6. CRIAR CUBOS COM DIFERENTES TEXTURAS
        std::vector<TexturedCube> cubes;

        // Cubo central com brick
        cubes.push_back(CreateTexturedCube(brickTex, glm::vec3(0.0f, 0.0f, 0.0f)));

        // Cubos ao redor com texturas coloridas
        cubes.push_back(CreateTexturedCube(redTex, glm::vec3(2.0f, 0.5f, -1.0f)));
        cubes.push_back(CreateTexturedCube(blueTex, glm::vec3(-2.0f, 0.5f, -1.0f)));
        cubes.push_back(CreateTexturedCube(greenTex, glm::vec3(1.5f, -0.2f, -2.5f)));
        cubes.push_back(CreateTexturedCube(checkerTex, glm::vec3(-1.8f, 0.3f, -2.5f)));
        cubes.push_back(CreateTexturedCube(brickTex, glm::vec3(2.2f, 0.8f, 1.5f)));
        cubes.push_back(CreateTexturedCube(checkerTex, glm::vec3(-2.2f, 0.8f, 1.5f)));

        std::cout << "\n✓ " << cubes.size() << " cubos criados com texturas\n";

        // Estatísticas das texturas
        int texCount;
        size_t texMemory;
        TextureManager::GetInstance().GetStats(texCount, texMemory);
        std::cout << "✓ " << texCount << " texturas carregadas (" << texMemory << " bytes)\n";

        std::cout << "\n=== CONTROLES ===\n";
        std::cout << "WASD: Mover câmera\n";
        std::cout << "Mouse: Olhar ao redor\n";
        std::cout << "F3: Toggle debug\n";
        std::cout << "ESC: Sair\n";
        std::cout << "==================\n";

        // Loop principal
        while (!glfwWindowShouldClose(window.GetNativeWindow())) {
            // Calcular delta time
            float currentFrame = glfwGetTime();
            g_DeltaTime = currentFrame - g_LastFrame;
            g_LastFrame = currentFrame;

            // Processar input
            Input::GetInstance().Update();
            EventManager::GetInstance().ProcessEvents();

            // Movimento da câmera
            if (Input::GetInstance().IsKeyPressed(GLFW_KEY_W))
                g_Camera.ProcessKeyboard(CameraMovement::FORWARD, g_DeltaTime);
            if (Input::GetInstance().IsKeyPressed(GLFW_KEY_S))
                g_Camera.ProcessKeyboard(CameraMovement::BACKWARD, g_DeltaTime);
            if (Input::GetInstance().IsKeyPressed(GLFW_KEY_A))
                g_Camera.ProcessKeyboard(CameraMovement::LEFT, g_DeltaTime);
            if (Input::GetInstance().IsKeyPressed(GLFW_KEY_D))
                g_Camera.ProcessKeyboard(CameraMovement::RIGHT, g_DeltaTime);
            if (Input::GetInstance().IsKeyPressed(GLFW_KEY_SPACE))
                g_Camera.ProcessKeyboard(CameraMovement::UP, g_DeltaTime);
            if (Input::GetInstance().IsKeyPressed(GLFW_KEY_LEFT_SHIFT))
                g_Camera.ProcessKeyboard(CameraMovement::DOWN, g_DeltaTime);

            // Mouse look
            glm::vec2 mouseDelta = Input::GetInstance().GetMouseDelta();
            g_Camera.ProcessMouseMovement(mouseDelta.x, -mouseDelta.y);

            // Scroll para zoom
            glm::vec2 scroll = Input::GetInstance().GetMouseScroll();
            if (scroll.y != 0) {
                g_Camera.ProcessMouseScroll(scroll.y);
            }

            // Toggle debug com F3
            if (Input::GetInstance().IsKeyJustPressed(GLFW_KEY_F3)) {
                g_ShowDebugInfo = !g_ShowDebugInfo;
            }

            // Sair com ESC
            if (Input::GetInstance().IsKeyPressed(GLFW_KEY_ESCAPE)) {
                break;
            }

            // Renderizar
            glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

            shader.Bind();
            shader.SetMat4("u_View", g_Camera.GetViewMatrix());
            shader.SetMat4("u_Projection", g_Camera.GetProjectionMatrix());
            shader.SetVec3("u_ViewPos", g_Camera.GetPosition());

            // Luz giratória para efeito dinâmico
            float time = glfwGetTime();
            glm::vec3 lightPos(sin(time) * 3.0f, 3.0f, cos(time) * 3.0f);
            shader.SetVec3("u_LightPos", lightPos);
            shader.SetVec3("u_LightColor", glm::vec3(1.0f, 1.0f, 1.0f));

            // Desenhar todos os cubos
            for (auto &cube: cubes) {
                // Atualizar rotação
                cube.rotation += 20.0f * g_DeltaTime;

                glm::mat4 model = glm::mat4(1.0f);
                model = glm::translate(model, cube.position);
                model = glm::rotate(model, glm::radians(cube.rotation), glm::vec3(0.5f, 1.0f, 0.3f));

                shader.SetMat4("u_Model", model);
                shader.SetBool("u_UseTexture", true);
                shader.SetVec4("u_Color", cube.color);

                // Bind da textura do cubo
                if (cube.texture) {
                    cube.texture->Bind(0);
                    shader.SetInt("u_Texture", 0);
                }

                glBindVertexArray(cube.VAO);
                glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, 0);
            }

            // Debug info no console (a cada 60 frames)
            static int frameCount = 0;
            frameCount++;
            if (g_ShowDebugInfo && frameCount % 60 == 0) {
                system("cls"); // Limpa console no Windows
                std::cout << "\n=== Progress Engine - Debug ===\n";
                std::cout << "FPS: " << 1.0f / g_DeltaTime << "\n";
                std::cout << "Câmera: ("
                        << g_Camera.GetPosition().x << ", "
                        << g_Camera.GetPosition().y << ", "
                        << g_Camera.GetPosition().z << ")\n";
                std::cout << "FOV: " << g_Camera.GetFOV() << "\n";

                int texCount;
                size_t texMemory;
                TextureManager::GetInstance().GetStats(texCount, texMemory);
                std::cout << "Texturas: " << texCount << " (" << texMemory << " bytes)\n";
                std::cout << "Cubos: " << cubes.size() << "\n";
                std::cout << "===============================\n";
            }

            window.OnUpdate();
        }

        // Limpeza (os smart pointers liberam as texturas automaticamente)
        std::cout << "\nFinalizando...\n";
    } catch (const std::exception &e) {
        std::cerr << "\n❌ ERRO: " << e.what() << std::endl;
        return -1;
    }

    return 0;
}
