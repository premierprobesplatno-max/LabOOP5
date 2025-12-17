#include <iostream>
#include <string>
#include <vector>
#include <memory>

// Перечисление для типа книги
enum class BookType {
    FICTION,    // Художественная
    TECHNICAL   // Техническая
};

// Класс книги
class Book {
private:
    std::string author;
    std::string title;
    BookType type;

public:
    // Конструктор с проверками
    Book(const std::string& author, const std::string& title, BookType type) {
        if (author.empty()) {
            throw std::invalid_argument("Автор не может быть пустым");
        }
        if (title.empty()) {
            throw std::invalid_argument("Название не может быть пустым");
        }
        
        this->author = author;
        this->title = title;
        this->type = type;
    }

    // Геттеры
    const std::string& getAuthor() const { return author; }
    const std::string& getTitle() const { return title; }
    BookType getType() const { return type; }

    // Метод для получения строкового представления типа
    std::string getTypeString() const {
        switch (type) {
            case BookType::FICTION: return "Художественная";
            case BookType::TECHNICAL: return "Техническая";
            default: return "Неизвестный тип";
        }
    }
};

// Функция для вывода статистики с использованием switch
void printStatisticsWithSwitch(const std::vector<std::unique_ptr<Book>>& library) {
    int fictionCount = 0;
    int technicalCount = 0;

    for (const auto& book : library) {
        switch (book->getType()) {
            case BookType::FICTION:
                fictionCount++;
                break;
            case BookType::TECHNICAL:
                technicalCount++;
                break;
        }
    }

    std::cout << "\n=== Статистика (с использованием switch) ===\n";
    std::cout << "Художественная литература: " << fictionCount << " книг\n";
    std::cout << "Техническая литература: " << technicalCount << " книг\n";
    std::cout << "Всего книг: " << library.size() << "\n";
}

// Функция для вывода статистики без использования switch
void printStatisticsWithoutSwitch(const std::vector<std::unique_ptr<Book>>& library) {
    int fictionCount = 0;
    int technicalCount = 0;

    for (const auto& book : library) {
        if (book->getType() == BookType::FICTION) {
            fictionCount++;
        } else if (book->getType() == BookType::TECHNICAL) {
            technicalCount++;
        }
    }

    std::cout << "\n=== Статистика (без использования switch) ===\n";
    std::cout << "Художественная литература: " << fictionCount << " книг\n";
    std::cout << "Техническая литература: " << technicalCount << " книг\n";
    std::cout << "Всего книг: " << library.size() << "\n";
}

// Функция для вывода информации о всех книгах
void printAllBooks(const std::vector<std::unique_ptr<Book>>& library) {
    std::cout << "\n=== Все книги в библиотеке ===\n";
    for (size_t i = 0; i < library.size(); ++i) {
        const auto& book = library[i];
        std::cout << i + 1 << ". \"" << book->getTitle() << "\" - " 
                  << book->getAuthor() << " (" << book->getTypeString() << ")\n";
    }
}

int main() {
    // Создаем библиотеку с использованием умных указателей для автоматического управления памятью
    std::vector<std::unique_ptr<Book>> library;

    try {
        // Наполняем библиотеку книгами
        library.push_back(std::make_unique<Book>("Лев Толстой", "Война и мир", BookType::FICTION));
        library.push_back(std::make_unique<Book>("Федор Достоевский", "Преступление и наказание", BookType::FICTION));
        library.push_back(std::make_unique<Book>("Антон Чехов", "Вишневый сад", BookType::FICTION));
        library.push_back(std::make_unique<Book>("Бьярне Страуструп", "Язык программирования C++", BookType::TECHNICAL));
        library.push_back(std::make_unique<Book>("Дональд Кнут", "Искусство программирования", BookType::TECHNICAL));
        library.push_back(std::make_unique<Book>("Эндрю Таненбаум", "Современные операционные системы", BookType::TECHNICAL));
        library.push_back(std::make_unique<Book>("Александр Пушкин", "Евгений Онегин", BookType::FICTION));

        // Выводим информацию о всех книгах
        printAllBooks(library);

        // Выводим статистику с использованием switch
        printStatisticsWithSwitch(library);

        // Выводим статистику без использования switch
        printStatisticsWithoutSwitch(library);

    } catch (const std::exception& e) {
        std::cerr << "Ошибка: " << e.what() << std::endl;
        return 1;
    }

    // Память автоматически освобождается благодаря умным указателям
    return 0;
}
