#include <iostream>
#include <vector>
#include <memory>
#include <random>
#include <ctime>
#include <string>  // Добавлен этот заголовок для std::to_string

// Базовый класс
class Base {
protected:
    int id;
    Base(int i) : id(i) {}
    
public:
    virtual ~Base() {
        std::cout << "Base destructor for id: " << id << std::endl;
    }
    
    virtual void showType() const {
        std::cout << "Base class object, ID: " << id << std::endl;
    }
    
    virtual void specialMethod() const {
        std::cout << "Base special method called for ID: " << id << std::endl;
    }
    
    virtual Base* clone() const {
        return new Base(*this);
    }
    
    // Статический метод для создания объектов Base
    static Base* createBase(int id) {
        return new Base(id);
    }
};

// Производный класс
class Derived : public Base {
protected:
    std::string tag;
    
    Derived(int i, const std::string& t) : Base(i), tag(t) {}
    
public:
    ~Derived() override {
        std::cout << "Derived destructor for id: " << id << ", tag: " << tag << std::endl;
    }
    
    void showType() const override {
        std::cout << "Derived class object, ID: " << id << ", Tag: " << tag << std::endl;
    }
    
    void specialMethod() const override {
        std::cout << "DERIVED SPECIAL METHOD - ID: " << id << ", TAG: " << tag << std::endl;
    }
    
    void derivedOnlyMethod() const {
        std::cout << "This method exists only in Derived class! Tag: " << tag << std::endl;
    }
    
    Base* clone() const override {
        return new Derived(*this);
    }
    
    // Статический метод для создания объектов Derived
    static Derived* createDerived(int id, const std::string& tag) {
        return new Derived(id, tag);
    }
};

// Функция для добавления в хранилище
void add(std::vector<Base*>& storage, Base* obj) {
    storage.push_back(obj);
}

// Функция для случайного создания объектов
Base* createRandomObject() {
    static std::mt19937 gen(std::time(nullptr));
    static std::uniform_int_distribution<int> idDist(1, 1000);
    static std::uniform_int_distribution<int> typeDist(0, 1);
    
    int id = idDist(gen);
    
    if (typeDist(gen) == 0) {
        // Создаем Base через статический метод
        return Base::createBase(id);
    } else {
        // Создаем Derived через статический метод
        static const std::string tags[] = {"Alpha", "Beta", "Gamma", "Delta", "Epsilon"};
        static std::uniform_int_distribution<int> tagDist(0, 4);
        std::string tag = tags[tagDist(gen)] + "_" + std::to_string(id);
        return Derived::createDerived(id, tag);
    }
}

int main() {
    std::vector<Base*> storage;
    
    std::cout << "=== CREATING OBJECTS ===" << std::endl;
    
    // Создаем случайные объекты и добавляем их в хранилище
    for (int i = 0; i < 8; ++i) {
        Base* obj = createRandomObject();
        std::cout << "Created object: ";
        obj->showType();
        
        // Создаем копию и добавляем в хранилище
        add(storage, obj->clone());
        // Удаляем оригинальный объект, так как мы работаем с копиями
        delete obj;
    }
    
    std::cout << "\n=== DEMONSTRATING POLYMORPHISM ===" << std::endl;
    
    // Демонстрируем разницу в поведении объектов
    for (size_t i = 0; i < storage.size(); ++i) {
        std::cout << "Object " << i + 1 << " in storage:" << std::endl;
        
        // Показываем тип (полиморфное поведение)
        std::cout << "  showType(): ";
        storage[i]->showType();
        
        // Вызываем специальный метод (полиморфное поведение)
        std::cout << "  specialMethod(): ";
        storage[i]->specialMethod();
        
        // Пытаемся использовать dynamic_cast для проверки типа
        Derived* derivedPtr = dynamic_cast<Derived*>(storage[i]);
        if (derivedPtr) {
            std::cout << "  derivedOnlyMethod(): ";
            derivedPtr->derivedOnlyMethod();
        } else {
            std::cout << "  This is Base object - no derivedOnlyMethod()" << std::endl;
        }
        
        std::cout << std::endl;
    }
    
    std::cout << "=== RELEASING RESOURCES ===" << std::endl;
    
    // Освобождаем все ресурсы
    for (auto ptr : storage) {
        delete ptr;
    }
    storage.clear();
    
    std::cout << "All resources released!" << std::endl;
    
    return 0;
}