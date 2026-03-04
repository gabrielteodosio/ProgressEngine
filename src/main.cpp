#include <iostream>
#include <memory>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include "Core/Window.h"
#include "Core/Input.h"
#include "Events/EventManager.h"
#include "Renderer/Shader.h"
#include "Scene/Camera.h"

// Usando o namespace para facilitar
using namespace ProgressEngine;

// Variáveis globais
Camera g_Camera(glm::vec3(0.0f, 2.0f, 8.0f)); // Câmera mais alta para ver melhor
float g_DeltaTime = 0.0f;
float g_LastFrame = 0.0f;
bool g_ShowDebugInfo = true;

// Função para processar eventos (pode ser expandida depois)
void SetupEventCallbacks() {
    auto &eventManager = EventManager::GetInstance();

    // Exemplo de subscription a eventos (opcional)
    eventManager.Subscribe<KeyPressedEvent>([](Event &e) {
        KeyPressedEvent &keyEvent = static_cast<KeyPressedEvent &>(e);
        if (keyEvent.GetKeyCode() == GLFW_KEY_F1) {
            g_ShowDebugInfo = !g_ShowDebugInfo;
            std::cout << "Debug info: " << (g_ShowDebugInfo ? "ON" : "OFF") << std::endl;
        }
    });
}

// Função para configurar todas as ações de input
void SetupInputActions() {
    auto &input = Input::GetInstance();

    // === Ações de Movimento ===
    InputAction moveForward("MoveForward");
    moveForward.primaryKey = GLFW_KEY_W;
    moveForward.secondaryKey = GLFW_KEY_UP;
    input.RegisterAction(moveForward);

    InputAction moveBackward("MoveBackward");
    moveBackward.primaryKey = GLFW_KEY_S;
    moveBackward.secondaryKey = GLFW_KEY_DOWN;
    input.RegisterAction(moveBackward);

    InputAction moveLeft("MoveLeft");
    moveLeft.primaryKey = GLFW_KEY_A;
    moveLeft.secondaryKey = GLFW_KEY_LEFT;
    input.RegisterAction(moveLeft);

    InputAction moveRight("MoveRight");
    moveRight.primaryKey = GLFW_KEY_D;
    moveRight.secondaryKey = GLFW_KEY_RIGHT;
    input.RegisterAction(moveRight);

    InputAction moveUp("MoveUp");
    moveUp.primaryKey = GLFW_KEY_SPACE;
    input.RegisterAction(moveUp);

    InputAction moveDown("MoveDown");
    moveDown.primaryKey = GLFW_KEY_LEFT_SHIFT;
    input.RegisterAction(moveDown);

    // === Ações de Ação ===
    InputAction action("Action");
    action.primaryKey = GLFW_KEY_E;
    action.primaryMouse = GLFW_MOUSE_BUTTON_LEFT;
    input.RegisterAction(action);

    InputAction secondaryAction("SecondaryAction");
    secondaryAction.primaryKey = GLFW_KEY_F;
    secondaryAction.primaryMouse = GLFW_MOUSE_BUTTON_RIGHT;
    input.RegisterAction(secondaryAction);

    // === Ações de Menu ===
    InputAction pause("Pause");
    pause.primaryKey = GLFW_KEY_ESCAPE;
    input.RegisterAction(pause);

    InputAction debug("Debug");
    debug.primaryKey = GLFW_KEY_F3;
    input.RegisterAction(debug);

    // === Axes (analógico) ===
    InputAxis horizontal("Horizontal");
    horizontal.negativeKey = GLFW_KEY_A;
    horizontal.positiveKey = GLFW_KEY_D;
    horizontal.sensitivity = 1.0f;
    input.RegisterAxis(horizontal);

    InputAxis vertical("Vertical");
    vertical.negativeKey = GLFW_KEY_S;
    vertical.positiveKey = GLFW_KEY_W;
    vertical.sensitivity = 1.0f;
    input.RegisterAxis(vertical);

    std::cout << "✓ Input actions configured\n";
}

// Função para criar e configurar um cubo/textura (placeholder)
GLuint CreateTestCube() {
    // Vértices de um cubo com posição, texcoord e normal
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

    GLuint VAO, VBO, EBO;
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);

    glBindVertexArray(VAO);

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

    return VAO;
}

// Função para desenhar informações de debug
void DrawDebugInfo(const Window &window, const Camera &camera, float deltaTime) {
    if (!g_ShowDebugInfo) return;

    // Por enquanto só imprime no console a cada 60 frames
    static int frameCount = 0;
    frameCount++;
    if (frameCount % 60 == 0) {
        system("cls"); // Limpa console no Windows
        std::cout << "\n=== Progress Engine - Debug Info ===\n";
        std::cout << "FPS: " << 1.0f / deltaTime << "\n";
        std::cout << "DeltaTime: " << deltaTime << "s\n";
        std::cout << "Window: " << window.GetWidth() << "x" << window.GetHeight() << "\n";
        std::cout << "Camera Position: ("
                << camera.GetPosition().x << ", "
                << camera.GetPosition().y << ", "
                << camera.GetPosition().z << ")\n";
        std::cout << "Camera Yaw/Pitch: " << camera.GetYaw() << " / " << camera.GetPitch() << "\n";
        std::cout << "FOV: " << camera.GetFOV() << "\n";
        std::cout << "\n=== Input Actions ===\n";
        std::cout << "Horizontal Axis: " << Input::GetInstance().GetAxis("Horizontal") << "\n";
        std::cout << "Vertical Axis: " << Input::GetInstance().GetAxis("Vertical") << "\n";
        std::cout << "Action: " << (Input::GetInstance().IsActionPressed("Action") ? "PRESSED" : "released") << "\n";
        std::cout << "========================\n";
    }
}

int main() {
    std::cout << "========================================\n";
    std::cout << "  Progress Engine - PS1/PS2 Style\n";
    std::cout << "  Todos os sistemas implementados:\n";
    std::cout << "  ✓ Window Manager\n";
    std::cout << "  ✓ Input System\n";
    std::cout << "  ✓ Event System\n";
    std::cout << "  ✓ Shader System\n";
    std::cout << "  ✓ Camera System\n";
    std::cout << "========================================\n";

    try {
        // 1. Configurar janela
        WindowProps props(
            "Progress Engine - PS1/PS2 Style",
            800,
            700,
            false
        );
        props.renderMode = RenderMode::PURE_PS1;
        props.maxFPS = 60;
        props.useNearestFiltering = true;
        props.vsync = true;

        Window window(props);
        std::cout << "✓ Window initialized\n";

        // 2. Inicializar Input
        Input::GetInstance().Initialize(window.GetNativeWindow());
        Input::GetInstance().SetCursorMode(GLFW_CURSOR_DISABLED); // Capturar mouse
        std::cout << "✓ Input system initialized\n";

        // 3. Configurar ações de input
        SetupInputActions();

        // 4. Configurar callbacks de evento
        SetupEventCallbacks();

        // 5. Configurar câmera
        g_Camera.SetAspectRatio(window.GetWidth() / window.GetHeight());
        g_Camera.SetMovementSpeed(3.0f); // Velocidade estilo PS1
        std::cout << "✓ Camera system initialized\n";

        // 6. Carregar shaders
        Shader shader("shaders/basic.vert", "shaders/basic.frag");
        std::cout << "✓ Shader system initialized\n";

        // 7. Criar geometria de teste
        GLuint cubeVAO = CreateTestCube();

        // Posições para múltiplos cubos (cena de teste)
        glm::vec3 cubePositions[] = {
            glm::vec3(0.0f, 0.0f, 0.0f),
            glm::vec3(2.0f, 0.5f, -2.0f),
            glm::vec3(-2.0f, 1.0f, -1.0f),
            glm::vec3(1.5f, -0.2f, -3.0f),
            glm::vec3(-1.8f, 0.3f, -2.5f),
            glm::vec3(2.2f, 0.8f, 1.0f),
            glm::vec3(-2.5f, 1.5f, 2.0f),
            glm::vec3(0.0f, 1.0f, -4.0f)
        };

        // Cores diferentes para cada cubo
        glm::vec4 cubeColors[] = {
            glm::vec4(0.8f, 0.2f, 0.2f, 1.0f), // Vermelho
            glm::vec4(0.2f, 0.8f, 0.2f, 1.0f), // Verde
            glm::vec4(0.2f, 0.2f, 0.8f, 1.0f), // Azul
            glm::vec4(0.8f, 0.8f, 0.2f, 1.0f), // Amarelo
            glm::vec4(0.8f, 0.2f, 0.8f, 1.0f), // Magenta
            glm::vec4(0.2f, 0.8f, 0.8f, 1.0f), // Ciano
            glm::vec4(0.5f, 0.3f, 0.1f, 1.0f), // Marrom
            glm::vec4(0.7f, 0.7f, 0.7f, 1.0f) // Cinza
        };

        std::cout << "\n=== CONTROLES ===\n";
        std::cout << "WASD / Setas: Mover\n";
        std::cout << "Mouse: Olhar ao redor\n";
        std::cout << "Espaço: Subir\n";
        std::cout << "Shift: Descer\n";
        std::cout << "E / Clique: Ação (teste)\n";
        std::cout << "F3: Debug info\n";
        std::cout << "ESC: Sair\n";
        std::cout << "==================\n";

        // Loop principal
        while (!glfwWindowShouldClose(window.GetNativeWindow())) {
            // Calcular delta time
            float currentFrame = glfwGetTime();
            g_DeltaTime = currentFrame - g_LastFrame;
            g_LastFrame = currentFrame;

            // Processar input e eventos
            Input::GetInstance().Update();
            EventManager::GetInstance().ProcessEvents();

            // Verificar pause (ESC)
            if (Input::GetInstance().IsActionPressed("Pause")) {
                glfwSetWindowShouldClose(window.GetNativeWindow(), true);
            }

            // Movimento da câmera usando ações
            if (Input::GetInstance().IsActionPressed("MoveForward")) {
                g_Camera.ProcessKeyboard(CameraMovement::FORWARD, g_DeltaTime);
            }
            if (Input::GetInstance().IsActionPressed("MoveBackward")) {
                g_Camera.ProcessKeyboard(CameraMovement::BACKWARD, g_DeltaTime);
            }
            if (Input::GetInstance().IsActionPressed("MoveLeft")) {
                g_Camera.ProcessKeyboard(CameraMovement::LEFT, g_DeltaTime);
            }
            if (Input::GetInstance().IsActionPressed("MoveRight")) {
                g_Camera.ProcessKeyboard(CameraMovement::RIGHT, g_DeltaTime);
            }
            if (Input::GetInstance().IsActionPressed("MoveUp")) {
                g_Camera.ProcessKeyboard(CameraMovement::UP, g_DeltaTime);
            }
            if (Input::GetInstance().IsActionPressed("MoveDown")) {
                g_Camera.ProcessKeyboard(CameraMovement::DOWN, g_DeltaTime);
            }

            // Teste de ações just pressed
            if (Input::GetInstance().IsActionJustPressed("Action")) {
                std::cout << "⚡ Action triggered!\n";
            }
            if (Input::GetInstance().IsActionJustPressed("SecondaryAction")) {
                std::cout << "⚡ Secondary action triggered!\n";
            }

            // Mouse look
            glm::vec2 mouseDelta = Input::GetInstance().GetMouseDelta();
            g_Camera.ProcessMouseMovement(mouseDelta.x, -mouseDelta.y);

            // Mouse scroll (zoom)
            glm::vec2 scroll = Input::GetInstance().GetMouseScroll();
            if (scroll.y != 0) {
                g_Camera.ProcessMouseScroll(scroll.y);
            }

            // Renderizar
            glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

            shader.Bind();
            shader.SetMat4("u_View", g_Camera.GetViewMatrix());
            shader.SetMat4("u_Projection", g_Camera.GetProjectionMatrix());
            shader.SetVec3("u_ViewPos", g_Camera.GetPosition());

            // Iluminação (luz giratória para dar mais vida)
            float time = glfwGetTime();
            glm::vec3 lightPos(sin(time) * 3.0f, 3.0f, cos(time) * 3.0f);
            shader.SetVec3("u_LightPos", lightPos);
            shader.SetVec3("u_LightColor", glm::vec3(1.0f, 1.0f, 1.0f));

            // Desenhar múltiplos cubos
            for (int i = 0; i < 8; i++) {
                glm::mat4 model = glm::mat4(1.0f);
                model = glm::translate(model, cubePositions[i]);

                // Rotação diferente para cada cubo
                float angle = 20.0f * i + time * 30.0f;
                model = glm::rotate(model, glm::radians(angle), glm::vec3(0.5f, 1.0f, 0.3f));

                shader.SetMat4("u_Model", model);
                shader.SetBool("u_UseTexture", false);
                shader.SetVec4("u_Color", cubeColors[i]);

                glBindVertexArray(cubeVAO);
                glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, 0);
            }

            // Desenhar info de debug
            DrawDebugInfo(window, g_Camera, g_DeltaTime);

            // Atualizar janela
            window.OnUpdate();
        }

        // Limpeza
        glDeleteVertexArrays(1, &cubeVAO);
    } catch (const std::exception &e) {
        std::cerr << "\n❌ ERRO FATAL: " << e.what() << std::endl;
        return -1;
    }

    std::cout << "\n✓ Programa finalizado com sucesso!\n";
    return 0;
}
