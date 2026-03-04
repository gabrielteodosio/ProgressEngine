#ifndef PROGRESSENGINE_INPUT_H
#define PROGRESSENGINE_INPUT_H

#include <string>
#include <unordered_map>
#include <functional>
#include <glm/glm.hpp>
#include <GLFW/glfw3.h>

namespace ProgressEngine {
    // Códigos de tecla (mapeamento GLFW)
    using KeyCode = int;
    using MouseButton = int;

    // Ações nomeadas (para rebinding)
    struct InputAction {
        std::string name;
        KeyCode primaryKey;
        KeyCode secondaryKey;
        MouseButton primaryMouse;
        MouseButton secondaryMouse;
        float deadZone; // Para gamepad

        InputAction(const std::string &n = "")
            : name(n), primaryKey(GLFW_KEY_UNKNOWN), secondaryKey(GLFW_KEY_UNKNOWN)
              , primaryMouse(GLFW_MOUSE_BUTTON_LAST), secondaryMouse(GLFW_MOUSE_BUTTON_LAST)
              , deadZone(0.2f) {
        }
    };

    // Estado de uma tecla/ação
    enum class InputState {
        Released,
        Pressed,
        JustPressed,
        JustReleased
    };

    // Axis para movimento (analógico)
    struct InputAxis {
        std::string name;
        KeyCode positiveKey;
        KeyCode negativeKey;
        float sensitivity;
        float value;
        float deadZone;

        InputAxis(const std::string &n = "")
            : name(n), positiveKey(GLFW_KEY_UNKNOWN), negativeKey(GLFW_KEY_UNKNOWN)
              , sensitivity(1.0f), value(0.0f), deadZone(0.2f) {
        }
    };

    class Input {
    public:
        static Input &GetInstance() {
            static Input instance;
            return instance;
        }

        // Inicialização (chamar depois de criar a janela)
        void Initialize(GLFWwindow *window);

        // Atualizar estado (chamar todo frame)
        void Update();

        // Verificar estado de teclas
        bool IsKeyPressed(KeyCode key) const;

        bool IsKeyJustPressed(KeyCode key) const;

        bool IsKeyJustReleased(KeyCode key) const;

        // Verificar estado do mouse
        bool IsMouseButtonPressed(MouseButton button) const;

        bool IsMouseButtonJustPressed(MouseButton button) const;

        bool IsMouseButtonJustReleased(MouseButton button) const;

        // Posição do mouse
        glm::vec2 GetMousePosition() const { return m_MousePosition; }
        glm::vec2 GetMouseDelta() const { return m_MouseDelta; }

        // Scroll do mouse
        glm::vec2 GetMouseScroll() const { return m_MouseScroll; }

        // Ações nomeadas (para rebinding)
        void RegisterAction(const InputAction &action);

        InputState GetActionState(const std::string &actionName);

        bool IsActionPressed(const std::string &actionName);

        bool IsActionJustPressed(const std::string &actionName);

        bool IsActionJustReleased(const std::string &actionName);

        // Axis (para movimento analógico)
        void RegisterAxis(const InputAxis &axis);

        float GetAxis(const std::string &axisName);

        // Configuração
        void SetCursorMode(int mode); // GLFW_CURSOR_NORMAL, GLFW_CURSOR_DISABLED, etc.
        void ShowCursor(bool show);

        void SetCursorPosition(const glm::vec2 &position);

        // Callbacks (para conectar com GLFW)
        static void KeyCallback(GLFWwindow *window, int key, int scancode, int action, int mods);

        static void MouseButtonCallback(GLFWwindow *window, int button, int action, int mods);

        static void MousePositionCallback(GLFWwindow *window, double xpos, double ypos);

        static void MouseScrollCallback(GLFWwindow *window, double xoffset, double yoffset);

    private:
        Input() = default;

        ~Input() = default;

        // Proibir cópia
        Input(const Input &) = delete;

        Input &operator=(const Input &) = delete;

        // Atualizar estado de uma tecla
        void UpdateKeyState(KeyCode key, int action);

        void UpdateMouseButtonState(MouseButton button, int action);

        // Mapear ação para teclas/botões
        bool CheckActionState(const InputAction &action, InputState state) const;

    private:
        GLFWwindow *m_Window = nullptr;

        // Estado das teclas
        std::unordered_map<KeyCode, InputState> m_KeyStates;
        std::unordered_map<MouseButton, InputState> m_MouseButtonStates;

        // Posição do mouse
        glm::vec2 m_MousePosition = glm::vec2(0.0f);
        glm::vec2 m_LastMousePosition = glm::vec2(0.0f);
        glm::vec2 m_MouseDelta = glm::vec2(0.0f);
        glm::vec2 m_MouseScroll = glm::vec2(0.0f);

        // Ações e axis registradas
        std::unordered_map<std::string, InputAction> m_Actions;
        std::unordered_map<std::string, InputAxis> m_Axes;

        // Flag para primeira atualização do mouse
        bool m_FirstMouse = true;
    };
} // namespace ProgressEngine

#endif // PROGRESSENGINE_INPUT_H
