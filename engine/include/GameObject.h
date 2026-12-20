#pragma once
#include "Component.h"
#include "Vec2.h"
#include "Renderer.h"
#include <SDL.h>
#include <memory>
#include <unordered_map>
#include <typeindex>
#include <type_traits>
#include <utility>
#include <cstdint>

class GameObject {
private:
    // контейнер для всех компонентов обекта
    std::unordered_map<std::type_index,std::unique_ptr<Component>> components;
    std::uint64_t id;
public:
    GameObject(float x, float y, SDL_Texture* tex = nullptr);
    std::uint64_t GetID() const { return id; }
    GameObject(const GameObject&) = delete;
    GameObject& operator=(const GameObject&) = delete;

    // virtual позволяет нам в будущем создавать классы-наследники (например, Player или Enemy), 
    // которые будут менять поведение этих функций
    virtual ~GameObject() = default;
    virtual void Update(float dt);
    virtual void Draw(Renderer* renderer, const Camera2D* camera = nullptr);
    //взаимодействие с объектами
    virtual bool TryInteract(const GameObject&, SDL_Scancode) {return false;}

    SDL_Rect GetCollider() const; //колизии
    
    // Получение локального коллайдера
    SDL_Rect GetLocalCollider() const;

    // Получение коллайдера в указанной позиции
    SDL_Rect GetColliderAt(const Vec2& worldPosition) const;
    
    // с кем он имеет коллизии
    bool CanCollideWith(const GameObject& other) const;

    //Основные свойсвта объекта
    Vec2 position;
    Vec2 velocity;
    SDL_Texture* texture = nullptr;
    int width = 100;
    int height = 100;

    // Сортировка и видимость не затрагивают физику объекта.
    int renderLayer = 0;
    bool visible = true;
    bool isSolid = false;
    bool movementBlocked = false;
    // Группа коллизий объекта
    int collisionGroup = 0;

    template<typename T, typename... Args>
    T& AddComponent(Args&&... args) {

        static_assert(
            std::is_base_of_v<Component, T>,
            "T must inherit from Component"
        );

        std::type_index type(typeid(T));

        // Проверяем, существует ли такой компонент
        auto it = components.find(type);

        if (it != components.end()) {
            return *static_cast<T*>(it->second.get());
        }

        // Создаем компонент
        auto component = std::make_unique<T>(
            std::forward<Args>(args)...
        );

        T& result = *component;

        // Передаем владение игровому объекту
        components.emplace(type, std::move(component)); //сразу создает внутри контейнера обект

        return result;
    }

    template<typename T>
    T* GetComponent() {
        auto it = components.find(std::type_index(typeid(T)));

        if (it == components.end()) {
            return nullptr;
        }

        return static_cast<T*>(it->second.get());
    }

    template<typename T>
    const T* GetComponent() const {
        auto it = components.find(std::type_index(typeid(T)));

        if (it == components.end()) {
            return nullptr;
        }

        return static_cast<const T*>(it->second.get());
    }

    template<typename T>
    bool HasComponent() const {
        return GetComponent<T>() != nullptr;
    }
};