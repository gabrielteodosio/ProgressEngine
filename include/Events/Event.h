#ifndef PROGRESSENGINE_EVENT_H
#define PROGRESSENGINE_EVENT_H

#include <string>
#include <functional>
#include <unordered_map>

namespace ProgressEngine {
    // Tipos de eventos
    enum class EventType {
        None = 0,
        KeyPressed, KeyReleased,
        MouseMoved, MouseScrolled, MouseButtonPressed, MouseButtonReleased,
        WindowResized, WindowClosed,
        GamepadConnected, GamepadDisconnected, GamepadButtonPressed, GamepadButtonReleased, GamepadAxisMoved
    };

    // Categorias de eventos (para filtragem)
    enum EventCategory {
        CategoryNone = 0,
        CategoryKeyboard = 1 << 0,
        CategoryMouse = 1 << 1,
        CategoryMouseButton = 1 << 2,
        CategoryGamepad = 1 << 3,
        CategoryWindow = 1 << 4,
        CategoryInput = CategoryKeyboard | CategoryMouse | CategoryMouseButton | CategoryGamepad
    };

    // Classe base de evento
    class Event {
    public:
        virtual ~Event() = default;

        virtual EventType GetEventType() const = 0;

        virtual int GetCategoryFlags() const = 0;

        virtual std::string ToString() const { return GetName(); }

        inline bool IsInCategory(EventCategory category) const {
            return GetCategoryFlags() & category;
        }

        // Para debug
        virtual const char *GetName() const = 0;

        bool Handled = false;
    };

    // Dispatcher de eventos
    class EventDispatcher {
    public:
        EventDispatcher(Event &event) : m_Event(event) {
        }

        template<typename T, typename F>
        bool Dispatch(const F &func) {
            if (m_Event.GetEventType() == T::GetStaticType()) {
                m_Event.Handled = func(static_cast<T &>(m_Event));
                return true;
            }
            return false;
        }

    private:
        Event &m_Event;
    };

    // Eventos específicos
    class KeyEvent : public Event {
    public:
        inline int GetKeyCode() const { return m_KeyCode; }

        virtual int GetCategoryFlags() const override { return CategoryKeyboard; }

    protected:
        KeyEvent(int keycode) : m_KeyCode(keycode) {
        }

        int m_KeyCode;
    };

    class KeyPressedEvent : public KeyEvent {
    public:
        KeyPressedEvent(int keycode, int repeatCount)
            : KeyEvent(keycode), m_RepeatCount(repeatCount) {
        }

        inline int GetRepeatCount() const { return m_RepeatCount; }

        virtual EventType GetEventType() const override { return GetStaticType(); }
        virtual const char *GetName() const override { return "KeyPressed"; }
        static EventType GetStaticType() { return EventType::KeyPressed; }

        virtual std::string ToString() const override {
            return "KeyPressedEvent: " + std::to_string(m_KeyCode) + " (" + std::to_string(m_RepeatCount) + " repeats)";
        }

    private:
        int m_RepeatCount;
    };

    class KeyReleasedEvent : public KeyEvent {
    public:
        KeyReleasedEvent(int keycode) : KeyEvent(keycode) {
        }

        virtual EventType GetEventType() const override { return GetStaticType(); }
        virtual const char *GetName() const override { return "KeyReleased"; }
        static EventType GetStaticType() { return EventType::KeyReleased; }

        virtual std::string ToString() const override {
            return "KeyReleasedEvent: " + std::to_string(m_KeyCode);
        }
    };

    class MouseMovedEvent : public Event {
    public:
        MouseMovedEvent(float x, float y) : m_MouseX(x), m_MouseY(y) {
        }

        inline float GetX() const { return m_MouseX; }
        inline float GetY() const { return m_MouseY; }

        virtual EventType GetEventType() const override { return GetStaticType(); }
        virtual const char *GetName() const override { return "MouseMoved"; }
        virtual int GetCategoryFlags() const override { return CategoryMouse; }
        static EventType GetStaticType() { return EventType::MouseMoved; }

        virtual std::string ToString() const override {
            return "MouseMovedEvent: " + std::to_string(m_MouseX) + ", " + std::to_string(m_MouseY);
        }

    private:
        float m_MouseX, m_MouseY;
    };

    class MouseScrolledEvent : public Event {
    public:
        MouseScrolledEvent(float xOffset, float yOffset) : m_XOffset(xOffset), m_YOffset(yOffset) {
        }

        inline float GetXOffset() const { return m_XOffset; }
        inline float GetYOffset() const { return m_YOffset; }

        virtual EventType GetEventType() const override { return GetStaticType(); }
        virtual const char *GetName() const override { return "MouseScrolled"; }
        virtual int GetCategoryFlags() const override { return CategoryMouse; }
        static EventType GetStaticType() { return EventType::MouseScrolled; }

        virtual std::string ToString() const override {
            return "MouseScrolledEvent: " + std::to_string(m_XOffset) + ", " + std::to_string(m_YOffset);
        }

    private:
        float m_XOffset, m_YOffset;
    };

    class MouseButtonEvent : public Event {
    public:
        inline int GetMouseButton() const { return m_Button; }

        virtual int GetCategoryFlags() const override { return CategoryMouseButton; }

    protected:
        MouseButtonEvent(int button) : m_Button(button) {
        }

        int m_Button;
    };

    class MouseButtonPressedEvent : public MouseButtonEvent {
    public:
        MouseButtonPressedEvent(int button) : MouseButtonEvent(button) {
        }

        virtual EventType GetEventType() const override { return GetStaticType(); }
        virtual const char *GetName() const override { return "MouseButtonPressed"; }
        static EventType GetStaticType() { return EventType::MouseButtonPressed; }

        virtual std::string ToString() const override {
            return "MouseButtonPressedEvent: " + std::to_string(m_Button);
        }
    };

    class MouseButtonReleasedEvent : public MouseButtonEvent {
    public:
        MouseButtonReleasedEvent(int button) : MouseButtonEvent(button) {
        }

        virtual EventType GetEventType() const override { return GetStaticType(); }
        virtual const char *GetName() const override { return "MouseButtonReleased"; }
        static EventType GetStaticType() { return EventType::MouseButtonReleased; }

        virtual std::string ToString() const override {
            return "MouseButtonReleasedEvent: " + std::to_string(m_Button);
        }
    };

    class WindowResizedEvent : public Event {
    public:
        WindowResizedEvent(int width, int height) : m_Width(width), m_Height(height) {
        }

        inline int GetWidth() const { return m_Width; }
        inline int GetHeight() const { return m_Height; }

        virtual EventType GetEventType() const override { return GetStaticType(); }
        virtual const char *GetName() const override { return "WindowResized"; }
        virtual int GetCategoryFlags() const override { return CategoryWindow; }
        static EventType GetStaticType() { return EventType::WindowResized; }

        virtual std::string ToString() const override {
            return "WindowResizedEvent: " + std::to_string(m_Width) + ", " + std::to_string(m_Height);
        }

    private:
        int m_Width, m_Height;
    };

    class WindowClosedEvent : public Event {
    public:
        WindowClosedEvent() = default;

        virtual EventType GetEventType() const override { return GetStaticType(); }
        virtual const char *GetName() const override { return "WindowClosed"; }
        virtual int GetCategoryFlags() const override { return CategoryWindow; }
        static EventType GetStaticType() { return EventType::WindowClosed; }
    };
} // namespace ProgressEngine

#endif // PROGRESSENGINE_EVENT_H
