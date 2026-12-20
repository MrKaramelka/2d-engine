#pragma once

#include <functional>
#include <unordered_map>
#include <typeindex>
#include <vector>
#include <memory>
#include <algorithm>
#include <utility>
#include <cstddef>

class EventManager {
public:
    using ListenerID = std::size_t;

private:
    // Универсальная функция обработки события
    using Handler = std::function<void(const void*)>;

    struct Listener {
        ListenerID id;
        std::shared_ptr<Handler> callback;
    };

    // Хранилище подписчиков для каждого типа события
    std::unordered_map<
        std::type_index,
        std::vector<Listener>
    > listeners;

    ListenerID nextID = 1;

public:

    // Подписка на событие
    template<typename Event>
    ListenerID Subscribe(
        std::function<void(const Event&)> callback
    ) {

        ListenerID id = nextID++;

        auto handler = std::make_shared<Handler>(
            [callback = std::move(callback)](
                const void* data
            ) {
                callback(
                    *static_cast<const Event*>(data)
                );
            }
        );

        listeners[std::type_index(typeid(Event))].push_back({
            id,
            handler
        });

        return id;
    }

    // Вызов события
    template<typename Event>
    void Emit(const Event& event) const {

        auto it = listeners.find(
            std::type_index(typeid(Event))
        );

        if (it == listeners.end()) {
            return;
        }

        // Создаём копию списка подписчиков
        auto currentListeners = it->second;

        for (const auto& listener : currentListeners) {
            (*listener.callback)(&event);
        }
    }

    // Отписка от события
    template<typename Event>
    void Unsubscribe(ListenerID id) {

        auto it = listeners.find(
            std::type_index(typeid(Event))
        );

        if (it == listeners.end()) {
            return;
        }

        auto& currentListeners = it->second;

        currentListeners.erase(
            std::remove_if(
                currentListeners.begin(),
                currentListeners.end(),

                [id](const Listener& listener) {
                    return listener.id == id;
                }
            ),

            currentListeners.end()
        );
    }
};