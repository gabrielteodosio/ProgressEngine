#include "Core/Input.h"
#include "Events/EventManager.h"
#include <iostream>

namespace ProgressEngine {
    void Input::Initialize(GLFWwindow *window) {
        m_Window = window;

        // Configurar callbacks do GLFW
        glfwSetKeyCallback(window, KeyCallback);
        glfwSetMouseButtonCallback(window, MouseButtonCallback);
        glfwSetCursorPosCallback(window, MousePositionCallback);
        glfwSetScrollCallback(window, MouseScrollCallback);

        // Inicializar estados
        m_KeyStates.clear();
        m_MouseButtonStates.clear();

        std::cout << "Input system initialized\n";
    }

    void Input::Update() {
        // Calcular delta do mouse
        m_MouseDelta = m_MousePosition - m_LastMousePosition;
        m_LastMousePosition = m_MousePosition;

        // Resetar scroll a cada frame
        m_MouseScroll = glm::vec2(0.0f);

        // Atualizar estados (Pressed/Released -> JustPressed/JustReleased)
        for (auto &[key, state]: m_KeyStates) {
            if (state == InputState::JustPressed) {
                state = InputState::Pressed;
            } else if (state == InputState::JustReleased) {
                state = InputState::Released;
            }
        }

        for (auto &[button, state]: m_MouseButtonStates) {
            if (state == InputState::JustPressed) {
                state = InputState::Pressed;
            } else if (state == InputState::JustReleased) {
                state = InputState::Released;
            }
        }
    }

    bool Input::IsKeyPressed(KeyCode key) const {
        auto it = m_KeyStates.find(key);
        if (it != m_KeyStates.end()) {
            return it->second == InputState::Pressed || it->second == InputState::JustPressed;
        }
        return false;
    }

    bool Input::IsKeyJustPressed(KeyCode key) const {
        auto it = m_KeyStates.find(key);
        if (it != m_KeyStates.end()) {
            return it->second == InputState::JustPressed;
        }
        return false;
    }

    bool Input::IsKeyJustReleased(KeyCode key) const {
        auto it = m_KeyStates.find(key);
        if (it != m_KeyStates.end()) {
            return it->second == InputState::JustReleased;
        }
        return false;
    }

    bool Input::IsMouseButtonPressed(MouseButton button) const {
        auto it = m_MouseButtonStates.find(button);
        if (it != m_MouseButtonStates.end()) {
            return it->second == InputState::Pressed || it->second == InputState::JustPressed;
        }
        return false;
    }

    bool Input::IsMouseButtonJustPressed(MouseButton button) const {
        auto it = m_MouseButtonStates.find(button);
        if (it != m_MouseButtonStates.end()) {
            return it->second == InputState::JustPressed;
        }
        return false;
    }

    bool Input::IsMouseButtonJustReleased(MouseButton button) const {
        auto it = m_MouseButtonStates.find(button);
        if (it != m_MouseButtonStates.end()) {
            return it->second == InputState::JustReleased;
        }
        return false;
    }

    void Input::RegisterAction(const InputAction &action) {
        m_Actions[action.name] = action;
        std::cout << "Registered action: " << action.name << "\n";
    }

    InputState Input::GetActionState(const std::string &actionName) {
        auto it = m_Actions.find(actionName);
        if (it == m_Actions.end()) return InputState::Released;

        const auto &action = it->second;

        // Verificar teclas
        if (IsKeyJustPressed(action.primaryKey) || IsKeyJustPressed(action.secondaryKey))
            return InputState::JustPressed;
        if (IsKeyPressed(action.primaryKey) || IsKeyPressed(action.secondaryKey))
            return InputState::Pressed;
        if (IsKeyJustReleased(action.primaryKey) || IsKeyJustReleased(action.secondaryKey))
            return InputState::JustReleased;

        // Verificar botões do mouse
        if (IsMouseButtonJustPressed(action.primaryMouse) || IsMouseButtonJustPressed(action.secondaryMouse))
            return InputState::JustPressed;
        if (IsMouseButtonPressed(action.primaryMouse) || IsMouseButtonPressed(action.secondaryMouse))
            return InputState::Pressed;
        if (IsMouseButtonJustReleased(action.primaryMouse) || IsMouseButtonJustReleased(action.secondaryMouse))
            return InputState::JustReleased;

        return InputState::Released;
    }

    bool Input::IsActionPressed(const std::string &actionName) {
        auto state = GetActionState(actionName);
        return state == InputState::Pressed || state == InputState::JustPressed;
    }

    bool Input::IsActionJustPressed(const std::string &actionName) {
        return GetActionState(actionName) == InputState::JustPressed;
    }

    bool Input::IsActionJustReleased(const std::string &actionName) {
        return GetActionState(actionName) == InputState::JustReleased;
    }

    void Input::RegisterAxis(const InputAxis &axis) {
        m_Axes[axis.name] = axis;
        std::cout << "Registered axis: " << axis.name << "\n";
    }

    float Input::GetAxis(const std::string &axisName) {
        auto it = m_Axes.find(axisName);
        if (it == m_Axes.end()) return 0.0f;

        auto &axis = it->second;
        float value = 0.0f;

        // Teclas positivas
        if (IsKeyPressed(axis.positiveKey)) value += 1.0f;
        // Teclas negativas
        if (IsKeyPressed(axis.negativeKey)) value -= 1.0f;

        axis.value = value * axis.sensitivity;
        return axis.value;
    }

    void Input::SetCursorMode(int mode) {
        glfwSetInputMode(m_Window, GLFW_CURSOR, mode);
    }

    void Input::ShowCursor(bool show) {
        glfwSetInputMode(m_Window, GLFW_CURSOR, show ? GLFW_CURSOR_NORMAL : GLFW_CURSOR_DISABLED);
    }

    void Input::SetCursorPosition(const glm::vec2 &position) {
        glfwSetCursorPos(m_Window, position.x, position.y);
    }

    void Input::UpdateKeyState(KeyCode key, int action) {
        InputState newState;
        switch (action) {
            case GLFW_PRESS:
                newState = InputState::JustPressed;
                break;
            case GLFW_RELEASE:
                newState = InputState::JustReleased;
                break;
            default:
                return;
        }

        m_KeyStates[key] = newState;
    }

    void Input::UpdateMouseButtonState(MouseButton button, int action) {
        InputState newState;
        switch (action) {
            case GLFW_PRESS:
                newState = InputState::JustPressed;
                break;
            case GLFW_RELEASE:
                newState = InputState::JustReleased;
                break;
            default:
                return;
        }

        m_MouseButtonStates[button] = newState;
    }

    // Callbacks estáticos
    void Input::KeyCallback(GLFWwindow *window, int key, int scancode, int action, int mods) {
        auto &input = Input::GetInstance();
        input.UpdateKeyState(key, action);

        // Disparar eventos
        if (action == GLFW_PRESS) {
            auto event = std::make_unique<KeyPressedEvent>(key, 0);
            EventManager::GetInstance().QueueEvent(std::move(event));
        } else if (action == GLFW_RELEASE) {
            auto event = std::make_unique<KeyReleasedEvent>(key);
            EventManager::GetInstance().QueueEvent(std::move(event));
        }
    }

    void Input::MouseButtonCallback(GLFWwindow *window, int button, int action, int mods) {
        auto &input = Input::GetInstance();
        input.UpdateMouseButtonState(button, action);

        if (action == GLFW_PRESS) {
            auto event = std::make_unique<MouseButtonPressedEvent>(button);
            EventManager::GetInstance().QueueEvent(std::move(event));
        } else if (action == GLFW_RELEASE) {
            auto event = std::make_unique<MouseButtonReleasedEvent>(button);
            EventManager::GetInstance().QueueEvent(std::move(event));
        }
    }

    void Input::MousePositionCallback(GLFWwindow *window, double xpos, double ypos) {
        auto &input = Input::GetInstance();

        if (input.m_FirstMouse) {
            input.m_LastMousePosition = glm::vec2(xpos, ypos);
            input.m_FirstMouse = false;
        }

        input.m_MousePosition = glm::vec2(xpos, ypos);

        auto event = std::make_unique<MouseMovedEvent>(xpos, ypos);
        EventManager::GetInstance().QueueEvent(std::move(event));
    }

    void Input::MouseScrollCallback(GLFWwindow *window, double xoffset, double yoffset) {
        auto &input = Input::GetInstance();
        input.m_MouseScroll = glm::vec2(xoffset, yoffset);

        auto event = std::make_unique<MouseScrolledEvent>(xoffset, yoffset);
        EventManager::GetInstance().QueueEvent(std::move(event));
    }
} // namespace ProgressEngine
