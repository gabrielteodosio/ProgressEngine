// src/Core/Window.h
#ifndef PROGRESSENGINE_WINDOW_H
#define PROGRESSENGINE_WINDOW_H

#include <string>
#include <functional>
#include <vector>
#include <GL/glew.h>
#include <GLFW/glfw3.h>

namespace ProgressEngine {
    // Modos de renderização para diferentes estilos
    enum class RenderMode {
        PURE_PS1, // 320x240, nearest filtering, 30fps
        PS2_ENHANCED, // 640x480, linear filtering, 60fps
        MODERN // Resolução nativa, filtros suaves
    };

    // Modos de aspect ratio
    enum class AspectRatio {
        AUTO, // Mantém proporção da resolução escolhida
        FORCE_4_3, // Força 4:3 (estilo PS1/PS2 clássico)
        FORCE_16_9, // Força 16:9 (widescreen)
        CUSTOM // Proporção personalizada
    };

    // Modos de scaling
    enum class ScalingMode {
        STRETCH, // Estica para preencher (pode distorcer)
        LETTERBOX, // Mantém proporção com barras pretas
        PILLARBOX, // Barras nas laterais para 4:3 em 16:9
        CROP // Corta para preencher (perde área visível)
    };

    // Estrutura para propriedades da janela
    struct WindowProps {
        std::string title;
        unsigned int width;
        unsigned int height;
        bool fullscreen;
        bool vsync;
        int glMajorVersion;
        int glMinorVersion;

        // Configurações de aspecto e scaling
        AspectRatio aspectRatioMode;
        ScalingMode scalingMode;
        float customAspectRatio;

        // Configurações de qualidade
        bool useNearestFiltering;
        int maxFPS;
        bool enableScanlines;
        bool enableColorBleeding;

        // Modo de renderização predefinido
        RenderMode renderMode;

        // Construtor com valores padrão PS1-style
        WindowProps(const std::string &title = "Progress Engine - PS1/PS2 Style",
                    unsigned int width = 640,
                    unsigned int height = 480,
                    bool fullscreen = false)
            : title(title)
              , width(width)
              , height(height)
              , fullscreen(fullscreen)
              , vsync(false)
              , glMajorVersion(3)
              , glMinorVersion(3)
              , aspectRatioMode(AspectRatio::FORCE_4_3)
              , scalingMode(ScalingMode::LETTERBOX)
              , customAspectRatio(4.0f / 3.0f)
              , useNearestFiltering(true)
              , maxFPS(30)
              , enableScanlines(false)
              , enableColorBleeding(false)
              , renderMode(RenderMode::PS2_ENHANCED) {
        }

        // Resoluções suportadas
        static const std::vector<std::pair<int, int> > SupportedResolutions;
    };

    // Classe principal da janela
    class Window {
    public:
        using EventCallbackFn = std::function<void(int, int, int, int)>;

        Window(const WindowProps &props = WindowProps());

        ~Window();

        // Impedir cópia
        Window(const Window &) = delete;

        Window &operator=(const Window &) = delete;

        // Ciclo de vida
        void OnUpdate();

        void OnEvent(int key, int scancode, int action, int mods);

        // Getters
        inline unsigned int GetWidth() const { return m_Data.width; }
        inline unsigned int GetHeight() const { return m_Data.height; }
        inline GLFWwindow *GetNativeWindow() const { return m_Window; }
        inline bool IsVSync() const { return m_Data.vsync; }

        // Setters
        void SetEventCallback(const EventCallbackFn &callback) { m_Data.EventCallback = callback; }

        void SetVSync(bool enabled);

        void SetRenderMode(RenderMode mode);

        void SetResolution(int width, int height);

        void SetAspectRatio(AspectRatio mode, float custom = 4.0f / 3.0f);

        void SetScalingMode(ScalingMode mode);

        // Utilitários
        void LimitFPS();

        void CalculateViewport(); // REMOVIDO o "Window::"
        void ForceResolution(int width, int height);

        void UseNativeResolution();

    private:
        // Inicialização
        bool Init(const WindowProps &props);

        void Shutdown();

        // Função auxiliar
        float GetTargetAspectRatio() const; // ADICIONADO

        // Callbacks estáticos do GLFW
        static void FramebufferSizeCallback(GLFWwindow *window, int width, int height);

        static void KeyCallback(GLFWwindow *window, int key, int scancode, int action, int mods);

        static void ErrorCallback(int error, const char *description);

    private:
        GLFWwindow *m_Window;

        // Estrutura para dados da janela
        struct WindowData {
            std::string title;
            unsigned int width;
            unsigned int height;
            bool vsync;
            int maxFPS;
            AspectRatio aspectRatioMode;
            ScalingMode scalingMode; // AGORA EXISTE
            float customAspectRatio;
            bool useNearestFiltering;
            EventCallbackFn EventCallback;
        } m_Data;

        // Controle de tempo
        double m_LastFrameTime;
        double m_FrameDelay;

        // Resolução alvo para rendering
        int m_TargetWidth;
        int m_TargetHeight;
    };
} // namespace ProgressEngine

#endif // PROGRESSENGINE_WINDOW_H
