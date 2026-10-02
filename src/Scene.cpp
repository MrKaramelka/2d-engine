#include "Scene.h"

GameObject* Scene::AddObject(std::unique_ptr<GameObject> obj) {
    // std::move передает владение объектом внутрь массива (вектора) сцены
    objects.push_back(std::move(obj));
    // Возвращаем ссылку на добавленный объект (back() берет последний элемент)
    return objects.back().get();
}

void Scene::Update(float dt) {
    for (auto& obj : objects) {
        obj->Update(dt);
    }
}

void Scene::Draw(Renderer* renderer) {
    for (auto& obj : objects) {
        obj->Draw(renderer);
    }
}