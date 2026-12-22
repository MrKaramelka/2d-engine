#include "PrefabManager.h"
#include "Health.h"
#include "Inventory.h"
#include <fstream>
#include <sstream>
#include <variant>
#include <map>
#include <cmath>
#include <limits>
#include <stdexcept>

// Регистрирует конфигурацию именованного шаблона.
bool PrefabManager::Register(std::string name, EntityConfig config) {
    if (name.empty() || builders.count(name))
        return false;
    return configs.emplace(std::move(name), std::move(config)).second;
}

// Регистрирует функцию создания объекта по имени.
bool PrefabManager::RegisterFactory(std::string name, Builder builder) {
    if (name.empty() || !builder || configs.count(name))
        return false;
    return builders.emplace(std::move(name), std::move(builder)).second;
}

// Создаёт объект из шаблона или пользовательской фабрики.
std::unique_ptr<GameObject> PrefabManager::Create(const std::string& name, Vec2 pos) {
    auto builder = builders.find(name);
    if (builder != builders.end())
        return builder->second(pos);
    auto it = configs.find(name);
    if (it == configs.end())
        return {};
    auto config = it->second;
    config.position = pos;
    return factory.Create(config);
}

// Создаёт объект и передаёт его во владение сцены.
GameObject* PrefabManager::Spawn(Scene& scene, const std::string& name, Vec2 pos) {
    auto object = Create(name, pos);
    return object ? scene.AddObject(std::move(object)) : nullptr;
}

namespace {
// Минимальный строгий JSON-парсер для конфигураций шаблонов.
// Поддерживает объекты, строки, числа и bool; неизвестные поля отклоняются.
struct Value;
using Object = std::map<std::string, Value>;
struct Value {
    std::variant<Object, std::string, double, bool> data;

    // Проверяет тип JSON-значения и возвращает данные.
    template <class T> const T& As() const {
        auto* p = std::get_if<T>(&data);
        if (!p)
            throw std::runtime_error("Unexpected JSON value type");
        return *p;
    }
};
class Parser {
    const std::string& text;
    std::size_t pos = 0;

    // Пропускает пробельные символы JSON.
    void Skip() {
        while (pos < text.size() &&
               (text[pos] == ' ' || text[pos] == '\n' || text[pos] == '\r' || text[pos] == '\t'))
            ++pos;
    }

    // Проверяет и при совпадении считывает символ.
    bool Eat(char c) {
        Skip();
        if (pos < text.size() && text[pos] == c) {
            ++pos;
            return true;
        }

        return false;
    }

    // Требует наличия ожидаемого символа JSON.
    void Expect(char c) {
        if (!Eat(c))
            throw std::runtime_error("Expected JSON punctuation at " + std::to_string(pos));
    }

    // Считывает строку JSON с обработкой экранирования.
    std::string String() {
        Expect('"');
        std::string result;
        while (pos < text.size()) {
            char c = text[pos++];
            if (c == '"')
                return result;
            if (static_cast<unsigned char>(c) < 32)
                throw std::runtime_error("Control character in JSON string");
            if (c == '\\') {
                if (pos == text.size())
                    break;
                c = text[pos++];
                switch (c) {
                case '"':
                case '\\':
                case '/':
                    break;
                case 'n':
                    c = '\n';
                    break;
                case 'r':
                    c = '\r';
                    break;
                case 't':
                    c = '\t';
                    break;
                case 'b':
                    c = '\b';
                    break;
                case 'f':
                    c = '\f';
                    break;
                default:
                    throw std::runtime_error("Use UTF-8 directly in JSON strings (no unicode escapes)");
                }
            }

            result += c;
        }

        throw std::runtime_error("Unterminated JSON string");
    }

    // Разбирает очередное JSON-значение с ограничением вложенности.
    Value Read(int depth) {
        if (depth > 16)
            throw std::runtime_error("JSON nesting too deep");
        Skip();
        if (Eat('{')) {
            Object object;
            if (!Eat('}')) {
                do {
                    auto key = String();
                    Expect(':');
                    if (!object.emplace(key, Read(depth + 1)).second)
                        throw std::runtime_error("Duplicate JSON key: " + key);
                } while (Eat(','));
                Expect('}');
            }

            return {std::move(object)};
        }

        if (pos < text.size() && text[pos] == '"')
            return {String()};
        if (text.compare(pos, 4, "true") == 0) {
            pos += 4;
            return {true};
        }

        if (text.compare(pos, 5, "false") == 0) {
            pos += 5;
            return {false};
        }

        const std::size_t start = pos;
        if (pos < text.size() && text[pos] == '-')
            ++pos;
        auto digits = [&]() {
            auto begin = pos;
            while (pos < text.size() && text[pos] >= '0' && text[pos] <= '9')
                ++pos;
            return pos > begin;
        };
        if (pos < text.size() && text[pos] == '0')
            ++pos;
        else if (!digits())
            throw std::runtime_error("Invalid JSON number");
        if (pos < text.size() && text[pos] == '.') {
            ++pos;
            if (!digits())
                throw std::runtime_error("Invalid fraction");
        }

        if (pos < text.size() && (text[pos] == 'e' || text[pos] == 'E')) {
            ++pos;
            if (pos < text.size() && (text[pos] == '+' || text[pos] == '-'))
                ++pos;
            if (!digits())
                throw std::runtime_error("Invalid exponent");
        }

        double number = std::stod(text.substr(start, pos - start));
        if (!std::isfinite(number))
            throw std::runtime_error("Non-finite number");
        return {number};
    }

  public:
    // Сохраняет входной JSON-текст.
    explicit Parser(const std::string& input) : text(input) {
    }

    // Разбирает документ и проверяет отсутствие лишних символов.
    Value Parse() {
        auto result = Read(0);
        Skip();
        if (pos != text.size())
            throw std::runtime_error("Unexpected trailing JSON data");
        return result;
    }
};

// Преобразует JSON-число в целое с проверкой диапазона.
int Int(const Value& value) {
    double n = value.As<double>();
    if (n != std::trunc(n) || n < std::numeric_limits<int>::min() || n > std::numeric_limits<int>::max())
        throw std::runtime_error("Expected integer");
    return static_cast<int>(n);
}

// Преобразует поля JSON в конфигурацию объекта.
EntityConfig Decode(const Object& object) {
    EntityConfig config;
    int hp = 0;
    bool inventory = false;
    for (auto& [key, val] : object) {
        if (key == "texture")
            config.textureKey = val.As<std::string>();
        else if (key == "fallback")
            config.fallbackTextureKey = val.As<std::string>();
        else if (key == "width")
            config.width = Int(val);
        else if (key == "height")
            config.height = Int(val);
        else if (key == "solid")
            config.isSolid = val.As<bool>();
        else if (key == "pickupId")
            config.pickupId = val.As<std::string>();
        else if (key == "health")
            hp = Int(val);
        else if (key == "inventory")
            inventory = val.As<bool>();
        else if (key == "type") {
            const auto& type = val.As<std::string>();
            if (type == "static")
                config.type = ObjectSpawnType::Static;
            else if (type == "animated")
                config.type = ObjectSpawnType::Animated;
            else if (type == "pickup")
                config.type = ObjectSpawnType::Pickup;
            else
                throw std::runtime_error("Unsupported prefab type: " + type);
        } else if (key == "animation") {
            for (auto& [field, v] : val.As<Object>()) {
                if (field == "frameWidth")
                    config.animation.frameWidth = Int(v);
                else if (field == "frameHeight")
                    config.animation.frameHeight = Int(v);
                else if (field == "frameCount")
                    config.animation.frameCount = Int(v);
                else if (field == "frameDuration")
                    config.animation.frameDuration = static_cast<float>(v.As<double>());
                else
                    throw std::runtime_error("Unknown animation field: " + field);
            }
        } else if (key == "collider") {
            ColliderConfig c;
            for (auto& [field, v] : val.As<Object>()) {
                if (field == "x")
                    c.offsetX = Int(v);
                else if (field == "y")
                    c.offsetY = Int(v);
                else if (field == "width")
                    c.width = Int(v);
                else if (field == "height")
                    c.height = Int(v);
                else
                    throw std::runtime_error("Unknown collider field: " + field);
            }

            if (c.width < 0 || c.height < 0)
                throw std::runtime_error("Invalid collider size");
            config.collider = c;
        } else
            throw std::runtime_error("Unknown prefab field: " + key);
    }

    if (config.width < 0 || config.height < 0 || hp < 0 || config.animation.frameCount <= 0 ||
        config.animation.frameWidth < 0 || config.animation.frameHeight < 0 ||
        !std::isfinite(config.animation.frameDuration) || config.animation.frameDuration <= 0)
        throw std::runtime_error("Invalid prefab dimensions, health or animation");
    if (hp || inventory)
        config.configure = [hp, inventory](GameObject& obj) {
            if (hp)
                obj.AddComponent<Health>(hp);
            if (inventory)
                obj.AddComponent<Inventory>();
        };
    return config;
}
}

// Загружает и регистрирует шаблоны из файла JSON.
bool PrefabManager::LoadJSON(const std::filesystem::path& path, std::string* error) {
    try {
        std::ifstream input(path);
        if (!input)
            throw std::runtime_error("Cannot open prefab file");
        std::ostringstream stream;
        stream << input.rdbuf();
        auto text = stream.str();
        if (text.compare(0, 3, "\xEF\xBB\xBF") == 0)
            text.erase(0, 3);
        auto parsed = Parser(text).Parse();
        std::unordered_map<std::string, EntityConfig> additions;
        for (auto& [name, value] : parsed.As<Object>()) {
            if (name.empty() || configs.count(name) || builders.count(name))
                throw std::runtime_error("Duplicate or empty prefab name: " + name);
            additions.emplace(name, Decode(value.As<Object>()));
        }

        configs.merge(additions);
        if (error)
            error->clear();
        return true;
    } catch (const std::exception& e) {
        if (error)
            *error = e.what();
        return false;
    }
}

// Создаёт объекты сцены по файлу размещений.
bool PrefabManager::SpawnJSON(Scene& scene, const std::filesystem::path& path, std::string* error) {
    try {
        std::ifstream input(path);
        if (!input)
            throw std::runtime_error("Cannot open layout file");
        std::ostringstream stream;
        stream << input.rdbuf();
        auto text = stream.str();
        if (text.compare(0, 3, "\xEF\xBB\xBF") == 0)
            text.erase(0, 3);
        auto parsed = Parser(text).Parse();
        std::vector<std::unique_ptr<GameObject>> objects;
        for (auto& [name, value] : parsed.As<Object>()) {
            const auto& fields = value.As<Object>();
            if (fields.size() != 3 || !fields.count("prefab") || !fields.count("x") || !fields.count("y"))
                throw std::runtime_error("Expected prefab,x,y for " + name);
            float x = static_cast<float>(fields.at("x").As<double>()),
                  y = static_cast<float>(fields.at("y").As<double>());
            if (!std::isfinite(x) || !std::isfinite(y))
                throw std::runtime_error("Invalid layout position");
            auto object = Create(fields.at("prefab").As<std::string>(), {x, y});
            if (!object)
                throw std::runtime_error("Unknown prefab in " + name);
            objects.push_back(std::move(object));
        }

        for (auto& object : objects)
            scene.AddObject(std::move(object));
        if (error)
            error->clear();
        return true;
    } catch (const std::exception& e) {
        if (error)
            *error = e.what();
        return false;
    }
}
