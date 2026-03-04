// src/Core/Window.cpp
#include "Core/Window.h"
#include <iostream>

namespace ProgressEngine {
    // Resoluções suportadas
    const std::vector<std::pair<int, int> > WindowProps::SupportedResolutions = {
        // PS1/PS2 clássicas (4:3)
        {256, 224}, // PS1 baixa
        {320, 240}, // PS1 padrão
        {512, 448}, // PS1 alta
        {640, 480}, // PS2 padrão
        {512, 512}, // Alguns jogos PS2

        // Widescreen (16:9)
        {640, 360}, // nHD
        {854, 480}, // FWVGA
        {1280, 720}, // HD
        {1920, 1080} // Full HD
    };

    // Callback de erro do GLFW
    void Window::ErrorCallback(int error, const char *description) {
        std::cerr << "GLFW Error (" << error << "): " << description << std::endl;
    }

    // Callback de redimensionamento
    void Window::FramebufferSizeCallback(GLFWwindow *window, int width, int height) {
        WindowData &data = *(WindowData *) glfwGetWindowUserPointer(window);
        data.width = width;
        data.height = height;

        // Recalcular viewport com base no novo tamanho
        Window *win = static_cast<Window *>(glfwGetWindowUserPointer(window));
        if (win) {
            win->CalculateViewport();
        }
    }

    // Callback de teclado
    void Window::KeyCallback(GLFWwindow *window, int key, int scancode, int action, int mods) {
        WindowData &data = *(WindowData *) glfwGetWindowUserPointer(window);
        if (data.EventCallback) {
            data.EventCallback(key, scancode, action, mods);
        }

        // Tecla ESC para sair
        if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS) {
            glfwSetWindowShouldClose(window, true);
        }
    }

    Window::Window(const WindowProps &props) {
        m_LastFrameTime = 0.0;
        m_FrameDelay = 1.0 / props.maxFPS;
        m_TargetWidth = props.width;
        m_TargetHeight = props.height;

        if (!Init(props)) {
            std::cerr << "Falha ao inicializar a janela!" << std::endl;
            throw std::runtime_error("Window initialization failed");
        }
    }

    Window::~Window() {
        Shutdown();
    }

    bool Window::Init(const WindowProps &props) {
        std::cout << "========================================\n";
        std::cout << "Inicializando Progress Engine\n";
        std::cout << "========================================\n";
        std::cout << "Modo: ";
        switch (props.renderMode) {
            case RenderMode::PURE_PS1: std::cout << "PS1 Puro";
                break;
            case RenderMode::PS2_ENHANCED: std::cout << "PS2 Enhanced";
                break;
            case RenderMode::MODERN: std::cout << "Moderno";
                break;
        }
        std::cout << "\nResolucao: " << props.width << "x" << props.height;
        std::cout << "\nFPS Maximo: " << props.maxFPS;
        std::cout << "\nFiltro de Textura: " << (props.useNearestFiltering ? "Pixelado (PS1)" : "Suave");
        std::cout << "\n========================================\n";

        // Configurar dados da janela
        m_Data.title = props.title;
        m_Data.width = props.width;
        m_Data.height = props.height;
        m_Data.vsync = props.vsync;
        m_Data.maxFPS = props.maxFPS;
        m_Data.aspectRatioMode = props.aspectRatioMode;
        m_Data.scalingMode = props.scalingMode; // AGORA FUNCIONA
        m_Data.customAspectRatio = props.customAspectRatio;
        m_Data.useNearestFiltering = props.useNearestFiltering;
        m_Data.EventCallback = nullptr;

        // Inicializar GLFW
        glfwSetErrorCallback(ErrorCallback);
        if (!glfwInit()) {
            std::cerr << "Falha ao inicializar GLFW!" << std::endl;
            return false;
        }

        // Configurar versão do OpenGL
        glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, props.glMajorVersion);
        glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, props.glMinorVersion);
        glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

        // Configurações retrô
        glfwWindowHint(GLFW_RESIZABLE, GLFW_FALSE);
        glfwWindowHint(GLFW_SAMPLES, 0);

        // Criar janela
        GLFWmonitor *monitor = props.fullscreen ? glfwGetPrimaryMonitor() : nullptr;
        m_Window = glfwCreateWindow(props.width, props.height,
                                    props.title.c_str(), monitor, nullptr);

        if (!m_Window) {
            std::cerr << "Falha ao criar janela GLFW!" << std::endl;
            glfwTerminate();
            return false;
        }

        // Configurar contexto OpenGL
        glfwMakeContextCurrent(m_Window);

        // Configurar ponteiro de dados da janela
        glfwSetWindowUserPointer(m_Window, &m_Data);

        // Configurar callbacks
        glfwSetFramebufferSizeCallback(m_Window, FramebufferSizeCallback);
        glfwSetKeyCallback(m_Window, KeyCallback);

        // Inicializar GLEW
        glewExperimental = GL_TRUE;
        GLenum err = glewInit();
        if (err != GLEW_OK) {
            std::cerr << "Falha ao inicializar GLEW: " << glewGetErrorString(err) << std::endl;
            return false;
        }

        // Configurar OpenGL
        glEnable(GL_DEPTH_TEST);
        glDepthFunc(GL_LESS);

        // Desabilitar features modernas
        glDisable(GL_MULTISAMPLE);
        glDisable(GL_BLEND);

        // Configurar filtros de textura
        GLint filter = m_Data.useNearestFiltering ? GL_NEAREST : GL_LINEAR;
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, filter);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, filter);

        // Cor de fundo
        glClearColor(0.0f, 0.0f, 0.0f, 1.0f);

        // Configurar VSync
        SetVSync(m_Data.vsync);

        // Calcular viewport inicial
        CalculateViewport();

        std::cout << "OpenGL Version: " << glGetString(GL_VERSION) << std::endl;
        std::cout << "Janela inicializada com sucesso!\n";
        std::cout << "========================================\n";

        return true;
    }

    void Window::Shutdown() {
        if (m_Window) {
            glfwDestroyWindow(m_Window);
            m_Window = nullptr;
        }
        glfwTerminate();
        std::cout << "Janela finalizada.\n";
    }

    void Window::OnUpdate() {
        LimitFPS();
        glfwSwapBuffers(m_Window);
        glfwPollEvents();
    }

    void Window::OnEvent(int key, int scancode, int action, int mods) {
        // Processamento adicional de eventos
    }

    void Window::SetVSync(bool enabled) {
        m_Data.vsync = enabled;
        glfwSwapInterval(enabled ? 1 : 0);
    }

    void Window::SetRenderMode(RenderMode mode) {
        switch (mode) {
            case RenderMode::PURE_PS1:
                SetResolution(320, 240);
                m_Data.useNearestFiltering = true;
                m_Data.maxFPS = 30;
                m_Data.aspectRatioMode = AspectRatio::FORCE_4_3;
                std::cout << "Modo PS1 Puro ativado\n";
                break;

            case RenderMode::PS2_ENHANCED:
                SetResolution(640, 480);
                m_Data.useNearestFiltering = true;
                m_Data.maxFPS = 60;
                m_Data.aspectRatioMode = AspectRatio::FORCE_4_3;
                std::cout << "Modo PS2 Enhanced ativado\n";
                break;

            case RenderMode::MODERN:
                UseNativeResolution();
                m_Data.useNearestFiltering = false;
                m_Data.maxFPS = 0; // Ilimitado
                m_Data.aspectRatioMode = AspectRatio::AUTO;
                std::cout << "Modo Moderno ativado\n";
                break;
        }

        m_FrameDelay = (m_Data.maxFPS > 0) ? 1.0 / m_Data.maxFPS : 0.0;
        CalculateViewport();
    }

    void Window::SetResolution(int width, int height) {
        m_TargetWidth = width;
        m_TargetHeight = height;
        glfwSetWindowSize(m_Window, width, height);
        CalculateViewport();
    }

    void Window::SetAspectRatio(AspectRatio mode, float custom) {
        m_Data.aspectRatioMode = mode;
        if (mode == AspectRatio::CUSTOM) {
            m_Data.customAspectRatio = custom;
        }
        CalculateViewport();
    }

    void Window::SetScalingMode(ScalingMode mode) {
        m_Data.scalingMode = mode;
        CalculateViewport();
    }

    // NOVA FUNÇÃO: GetTargetAspectRatio
    float Window::GetTargetAspectRatio() const {
        switch (m_Data.aspectRatioMode) {
            case AspectRatio::FORCE_4_3:
                return 4.0f / 3.0f;
            case AspectRatio::FORCE_16_9:
                return 16.0f / 9.0f;
            case AspectRatio::CUSTOM:
                return m_Data.customAspectRatio;
            default: // AUTO
                return (float) m_TargetWidth / (float) m_TargetHeight;
        }
    }

    void Window::CalculateViewport() {
        int windowWidth, windowHeight;
        glfwGetWindowSize(m_Window, &windowWidth, &windowHeight);

        float targetAspect = GetTargetAspectRatio(); // AGORA FUNCIONA
        float windowAspect = (float) windowWidth / (float) windowHeight;

        int viewportX = 0, viewportY = 0;
        int viewportWidth = windowWidth;
        int viewportHeight = windowHeight;

        switch (m_Data.scalingMode) {
            // AGORA FUNCIONA
            case ScalingMode::LETTERBOX:
                if (windowAspect > targetAspect) {
                    // Janela mais larga - barras laterais
                    viewportWidth = windowHeight * targetAspect;
                    viewportX = (windowWidth - viewportWidth) / 2;
                } else if (windowAspect < targetAspect) {
                    // Janela mais alta - barras superior/inferior
                    viewportHeight = windowWidth / targetAspect;
                    viewportY = (windowHeight - viewportHeight) / 2;
                }
                break;

            case ScalingMode::PILLARBOX:
                if (windowAspect < targetAspect) {
                    viewportHeight = windowWidth / targetAspect;
                    viewportY = (windowHeight - viewportHeight) / 2;
                } else {
                    viewportWidth = windowHeight * targetAspect;
                    viewportX = (windowWidth - viewportWidth) / 2;
                }
                break;

            case ScalingMode::CROP:
                if (windowAspect > targetAspect) {
                    viewportWidth = windowHeight * targetAspect;
                    viewportX = (windowWidth - viewportWidth) / 2;
                } else {
                    viewportHeight = windowWidth / targetAspect;
                    viewportY = (windowHeight - viewportHeight) / 2;
                }
                break;

            default: // STRETCH
                break;
        }

        glViewport(viewportX, viewportY, viewportWidth, viewportHeight);

        std::cout << "Viewport atualizado: " << viewportWidth << "x" << viewportHeight
                << " (Offset: " << viewportX << "," << viewportY << ")\n";
    }

    void Window::LimitFPS() {
        if (m_Data.maxFPS > 0) {
            double currentTime = glfwGetTime();
            double elapsed = currentTime - m_LastFrameTime;

            if (elapsed < m_FrameDelay) {
                double sleepTime = m_FrameDelay - elapsed;
                glfwWaitEventsTimeout(sleepTime);
            }

            m_LastFrameTime = currentTime;
        }
    }

    void Window::ForceResolution(int width, int height) {
        SetResolution(width, height);
    }

    void Window::UseNativeResolution() {
        const GLFWvidmode *mode = glfwGetVideoMode(glfwGetPrimaryMonitor());
        SetResolution(mode->width, mode->height);
    }
} // namespace ProgressEngine
