#pragma once
#include <functional>
#include <memory>
#include <vector>
#include <utility>

// Повторно использует объекты. Владелец обязан вернуть экземпляр через Release.
template<class T>
class ObjectPool {
    std::vector<std::unique_ptr<T>> available;
    std::function<std::unique_ptr<T>()> factory;
    std::function<void(T&)> reset;
    std::size_t capacity;
public:
    explicit ObjectPool(std::function<std::unique_ptr<T>()> factory,
        std::function<void(T&)> reset={},std::size_t capacity=256)
        :factory(std::move(factory)),reset(std::move(reset)),capacity(capacity){}
    std::unique_ptr<T> Acquire(){
        if(available.empty())return factory?factory():nullptr;
        auto object=std::move(available.back());available.pop_back();return object;
    }
    void Release(std::unique_ptr<T> object){
        if(!object||available.size()>=capacity)return;
        if(reset)reset(*object);available.push_back(std::move(object));
    }
    std::size_t Cached()const{return available.size();}
    void Clear(){available.clear();}
};

