#ifndef PROGRESSENGINE_EVENTMANAGER_H
#define PROGRESSENGINE_EVENTMANAGER_H

#include "Event.h"
#include <functional>
#include <vector>
#include <queue>
#include <memory>
#include <mutex>
#include <unordered_map>

namespace ProgressEngine {
    using EventCallback = std::function<void(Event &)>;

    class EventManager {
    public:
        static EventManager &GetInstance() {
            static EventManager instance;
            return instance;
        }

        // Subscrever para eventos
        template<typename T>
        void Subscribe(EventCallback callback) {
            size_t typeIndex = GetTypeIndex<T>();
            m_Subscribers[typeIndex].push_back(callback);
        }

        // Publicar evento imediatamente
        void Publish(Event &event) {
            DispatchEvent(event);
        }

        // Enfileirar evento para processamento no próximo frame
        void QueueEvent(std::unique_ptr<Event> event) {
            std::lock_guard<std::mutex> lock(m_QueueMutex);
            m_EventQueue.push(std::move(event));
        }

        // Processar todos os eventos enfileirados
        void ProcessEvents() {
            std::lock_guard<std::mutex> lock(m_QueueMutex);

            while (!m_EventQueue.empty()) {
                auto &event = m_EventQueue.front();
                DispatchEvent(*event);
                m_EventQueue.pop();
            }
        }

        // Limpar todos os subscribers
        void Clear() {
            m_Subscribers.clear();
        }

    private:
        EventManager() = default;

        ~EventManager() = default;

        // Proibir cópia
        EventManager(const EventManager &) = delete;

        EventManager &operator=(const EventManager &) = delete;

        // Obter índice do tipo (para usar como chave) - Versão para tipos
        template<typename T>
        static size_t GetTypeIndex() {
            static char dummy;
            return reinterpret_cast<size_t>(&dummy);
        }

        // Obter índice do tipo a partir do evento - Versão para instâncias
        size_t GetEventTypeIndex(const Event &event) const {
            switch (event.GetEventType()) {
                case EventType::KeyPressed: return GetTypeIndex<KeyPressedEvent>();
                case EventType::KeyReleased: return GetTypeIndex<KeyReleasedEvent>();
                case EventType::MouseMoved: return GetTypeIndex<MouseMovedEvent>();
                case EventType::MouseScrolled: return GetTypeIndex<MouseScrolledEvent>();
                case EventType::MouseButtonPressed: return GetTypeIndex<MouseButtonPressedEvent>();
                case EventType::MouseButtonReleased: return GetTypeIndex<MouseButtonReleasedEvent>();
                case EventType::WindowResized: return GetTypeIndex<WindowResizedEvent>();
                case EventType::WindowClosed: return GetTypeIndex<WindowClosedEvent>();
                default: return 0;
            }
        }

        void DispatchEvent(Event &event) {
            size_t typeIndex = GetEventTypeIndex(event);
            auto it = m_Subscribers.find(typeIndex);
            if (it != m_Subscribers.end()) {
                for (auto &callback: it->second) {
                    callback(event);
                    if (event.Handled) break;
                }
            }
        }

    private:
        std::unordered_map<size_t, std::vector<EventCallback> > m_Subscribers;
        std::queue<std::unique_ptr<Event> > m_EventQueue;
        std::mutex m_QueueMutex;
    };
} // namespace ProgressEngine

#endif // PROGRESSENGINE_EVENTMANAGER_H
