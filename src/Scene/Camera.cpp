#include "Scene/Camera.h"
#include <iostream>

namespace ProgressEngine {

    Camera::Camera(glm::vec3 position, glm::vec3 up, float yaw, float pitch)
        : m_Front(glm::vec3(0.0f, 0.0f, -1.0f))
        , m_MovementSpeed(2.5f)      // Mais lento como PS1
        , m_MouseSensitivity(0.1f)
        , m_FOV(45.0f)
        , m_AspectRatio(640.0f/480.0f)
        , m_NearPlane(0.1f)
        , m_FarPlane(100.0f)
        , m_FixedCamera(false)
        , m_TankControls(false)
    {
        m_Position = position;
        m_WorldUp = up;
        m_Yaw = yaw;
        m_Pitch = pitch;
        UpdateCameraVectors();

        std::cout << "Câmera criada em posição: ("
                  << position.x << ", " << position.y << ", " << position.z << ")\n";
    }

    Camera::Camera(float fov, float aspect, float nearPlane, float farPlane, glm::vec3 position)
        : m_Front(glm::vec3(0.0f, 0.0f, -1.0f))
        , m_MovementSpeed(2.5f)
        , m_MouseSensitivity(0.1f)
        , m_FOV(fov)
        , m_AspectRatio(aspect)
        , m_NearPlane(nearPlane)
        , m_FarPlane(farPlane)
        , m_FixedCamera(false)
        , m_TankControls(false)
    {
        m_Position = position;
        m_WorldUp = glm::vec3(0.0f, 1.0f, 0.0f);
        m_Yaw = -90.0f;
        m_Pitch = 0.0f;
        UpdateCameraVectors();
    }

    glm::mat4 Camera::GetViewMatrix() const {
        return glm::lookAt(m_Position, m_Position + m_Front, m_Up);
    }

    glm::mat4 Camera::GetProjectionMatrix() const {
        return glm::perspective(glm::radians(m_FOV), m_AspectRatio, m_NearPlane, m_FarPlane);
    }

    void Camera::ProcessKeyboard(CameraMovement direction, float deltaTime) {
        if (m_FixedCamera) return; // Câmera fixa não se move

        float velocity = m_MovementSpeed * deltaTime;

        if (m_TankControls) {
            // Controles estilo tanque (PS1) - gira em torno do próprio eixo
            switch (direction) {
                case CameraMovement::FORWARD:
                    m_Position += m_Front * velocity;
                    break;
                case CameraMovement::BACKWARD:
                    m_Position -= m_Front * velocity;
                    break;
                case CameraMovement::LEFT:
                    m_Yaw -= velocity * 50.0f; // Rotaciona em vez de strafe
                    UpdateCameraVectors();
                    break;
                case CameraMovement::RIGHT:
                    m_Yaw += velocity * 50.0f;
                    UpdateCameraVectors();
                    break;
                default:
                    break;
            }
        } else {
            // Controles modernos (FPS style)
            switch (direction) {
                case CameraMovement::FORWARD:
                    m_Position += m_Front * velocity;
                    break;
                case CameraMovement::BACKWARD:
                    m_Position -= m_Front * velocity;
                    break;
                case CameraMovement::LEFT:
                    m_Position -= m_Right * velocity;
                    break;
                case CameraMovement::RIGHT:
                    m_Position += m_Right * velocity;
                    break;
                case CameraMovement::UP:
                    m_Position += m_Up * velocity;
                    break;
                case CameraMovement::DOWN:
                    m_Position -= m_Up * velocity;
                    break;
            }
        }
    }

    void Camera::ProcessMouseMovement(float xOffset, float yOffset, bool constrainPitch) {
        if (m_FixedCamera) return;

        xOffset *= m_MouseSensitivity;
        yOffset *= m_MouseSensitivity;

        m_Yaw += xOffset;
        m_Pitch += yOffset;

        // Prevenir que a câmera vire de cabeça para baixo
        if (constrainPitch) {
            if (m_Pitch > 89.0f) m_Pitch = 89.0f;
            if (m_Pitch < -89.0f) m_Pitch = -89.0f;
        }

        UpdateCameraVectors();
    }

    void Camera::ProcessMouseScroll(float yOffset) {
        m_FOV -= yOffset;
        if (m_FOV < 1.0f) m_FOV = 1.0f;
        if (m_FOV > 45.0f) m_FOV = 45.0f; // FOV máximo estilo PS1
    }

    void Camera::SetTarget(const glm::vec3& target) {
        m_Front = glm::normalize(target - m_Position);
        // Calcular yaw e pitch a partir da direção
        m_Yaw = glm::degrees(atan2(m_Front.z, m_Front.x));
        m_Pitch = glm::degrees(asin(m_Front.y));
        UpdateCameraVectors();
    }

    void Camera::UpdateCameraVectors() {
        // Calcular o novo vetor Front
        glm::vec3 front;
        front.x = cos(glm::radians(m_Yaw)) * cos(glm::radians(m_Pitch));
        front.y = sin(glm::radians(m_Pitch));
        front.z = sin(glm::radians(m_Yaw)) * cos(glm::radians(m_Pitch));
        m_Front = glm::normalize(front);

        // Recalcular Right e Up
        m_Right = glm::normalize(glm::cross(m_Front, m_WorldUp));
        m_Up = glm::normalize(glm::cross(m_Right, m_Front));
    }

} // namespace ProgressEngine