#ifndef PROGRESSENGINE_CAMERA_H
#define PROGRESSENGINE_CAMERA_H

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

namespace ProgressEngine {
    // Opções de movimento da câmera
    enum class CameraMovement {
        FORWARD,
        BACKWARD,
        LEFT,
        RIGHT,
        UP,
        DOWN
    };

    // Câmera estilo FPS/PS1
    class Camera {
    public:
        // Construtor
        Camera(glm::vec3 position = glm::vec3(0.0f, 0.0f, 3.0f),
               glm::vec3 up = glm::vec3(0.0f, 1.0f, 0.0f),
               float yaw = -90.0f,
               float pitch = 0.0f);

        // Construtor com projeção personalizada
        Camera(float fov, float aspect, float nearPlane, float farPlane,
               glm::vec3 position = glm::vec3(0.0f, 0.0f, 3.0f));

        // Getters das matrizes
        glm::mat4 GetViewMatrix() const;

        glm::mat4 GetProjectionMatrix() const;

        // Processar entrada
        void ProcessKeyboard(CameraMovement direction, float deltaTime);

        void ProcessMouseMovement(float xOffset, float yOffset, bool constrainPitch = true);

        void ProcessMouseScroll(float yOffset);

        // Setters
        void SetPosition(const glm::vec3 &position) {
            m_Position = position;
            UpdateCameraVectors();
        }

        void SetTarget(const glm::vec3 &target);

        void SetAspectRatio(float aspect) { m_AspectRatio = aspect; }
        void SetFOV(float fov) { m_FOV = fov; }

        void SetClipPlanes(float nearPlane, float farPlane) {
            m_NearPlane = nearPlane;
            m_FarPlane = farPlane;
        }

        // Getters
        inline glm::vec3 GetPosition() const { return m_Position; }
        inline glm::vec3 GetFront() const { return m_Front; }
        inline glm::vec3 GetUp() const { return m_Up; }
        inline glm::vec3 GetRight() const { return m_Right; }
        inline float GetYaw() const { return m_Yaw; }
        inline float GetPitch() const { return m_Pitch; }
        inline float GetFOV() const { return m_FOV; }

        // Configurações de movimento (estilo PS1 - mais lento)
        void SetMovementSpeed(float speed) { m_MovementSpeed = speed; }
        void SetMouseSensitivity(float sensitivity) { m_MouseSensitivity = sensitivity; }

        // Modos especiais
        void SetFixedCamera(bool fixed) { m_FixedCamera = fixed; }
        void SetTankControls(bool tank) { m_TankControls = tank; } // Controles estilo tanque (PS1)

    private:
        void UpdateCameraVectors();

        // Atributos da câmera
        glm::vec3 m_Position;
        glm::vec3 m_Front;
        glm::vec3 m_Up;
        glm::vec3 m_Right;
        glm::vec3 m_WorldUp;

        // Ângulos (Euler)
        float m_Yaw;
        float m_Pitch;

        // Parâmetros de projeção
        float m_FOV;
        float m_AspectRatio;
        float m_NearPlane;
        float m_FarPlane;

        // Configurações de movimento
        float m_MovementSpeed;
        float m_MouseSensitivity;

        // Modos especiais
        bool m_FixedCamera; // Câmera fixa (estilo Resident Evil)
        bool m_TankControls; // Controles estilo tanque (PS1)
    };
} // namespace ProgressEngine

#endif // PROGRESSENGINE_CAMERA_H
