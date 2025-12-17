#include <iostream>
#include <vector>
#include <string>
#include <memory>

// Базовый класс Деталь
class Detail {
protected:
    std::string name;
    double weight;
    
    Detail(const std::string& n, double w) : name(n), weight(w) {}
    
public:
    virtual ~Detail() = default;
    
    virtual void showInfo() const {
        std::cout << "Деталь: " << name << ", Вес: " << weight << " кг" << std::endl;
    }
    
    virtual double getTotalWeight() const {
        return weight;
    }
    
    // Шаблонная дружественная функция для создания объектов
    template<typename T, typename... Args>
    friend std::shared_ptr<T> createObject(Args&&... args);
};

// Класс Сборка (наследуется от Детали)
class Assembly : public Detail {
protected:
    std::vector<std::shared_ptr<Detail>> components;
    
    Assembly(const std::string& n, double w) : Detail(n, w) {}
    
public:
    void addComponent(std::shared_ptr<Detail> component) {
        components.push_back(component);
    }
    
    void showInfo() const override {
        std::cout << "Сборка: " << name << ", Базовый вес: " << weight << " кг" << std::endl;
        std::cout << "Компоненты (" << components.size() << "):" << std::endl;
        for (const auto& component : components) {
            std::cout << "  - ";
            component->showInfo();
        }
    }
    
    double getTotalWeight() const override {
        double total = weight;
        for (const auto& component : components) {
            total += component->getTotalWeight();
        }
        return total;
    }
    
    template<typename T, typename... Args>
    friend std::shared_ptr<T> createObject(Args&&... args);
};

// Шаблонная функция для создания объектов
template<typename T, typename... Args>
std::shared_ptr<T> createObject(Args&&... args) {
    return std::shared_ptr<T>(new T(std::forward<Args>(args)...));
}

int main() {
    std::vector<std::shared_ptr<Detail>> storage;
    
    // Создаем детали и сборки с помощью дружественной функции
    auto bolt = createObject<Detail>("Болт M10", 0.1);
    auto nut = createObject<Detail>("Гайка M10", 0.05);
    auto washer = createObject<Detail>("Шайба 10мм", 0.02);
    auto bearing = createObject<Detail>("Подшипник 6000", 0.3);
    
    auto mechanism = createObject<Assembly>("Механизм привода", 1.5);
    mechanism->addComponent(bolt);
    mechanism->addComponent(nut);
    mechanism->addComponent(washer);
    mechanism->addComponent(bearing);
    
    auto frame = createObject<Detail>("Рама стальная", 5.0);
    auto motor = createObject<Detail>("Электродвигатель", 3.2);
    
    auto machine = createObject<Assembly>("Станок ЧПУ", 10.0);
    machine->addComponent(frame);
    machine->addComponent(motor);
    machine->addComponent(mechanism);
    
    // Помещаем все в хранилище
    storage.push_back(bolt);
    storage.push_back(nut);
    storage.push_back(washer);
    storage.push_back(bearing);
    storage.push_back(mechanism);
    storage.push_back(frame);
    storage.push_back(motor);
    storage.push_back(machine);
    
    // Выводим информацию о всех объектах
    std::cout << "=== ИНФОРМАЦИЯ О ВСЕХ ОБЪЕКТАХ ===" << std::endl;
    for (size_t i = 0; i < storage.size(); ++i) {
        std::cout << "Объект " << i + 1 << ": ";
        storage[i]->showInfo();
        std::cout << "Общий вес: " << storage[i]->getTotalWeight() << " кг" << std::endl;
        std::cout << "---" << std::endl;
    }
    
    return 0;
}
