#include <iostream>
#include <string>
using namespace std;
class Publication {
protected:
    string title;
    float price;
public:
    // Конструктор по умолчанию
    Publication() : title(""), price(0.0f) {}

    // Метод для ввода данных
    virtual void getdata() {
        cout << "Введите название: ";
        getline(cin, title);
        cout << "Введите цену: ";
        cin >> price;
        cin.ignore(); // Очистка буфера после ввода числа
    }
    // Метод для вывода данных
    virtual void putdata() const {
        cout << "Название: " << title << endl;
        cout << "Цена: " << price << " руб." << endl;
    }

    // Виртуальный деструктор для правильного удаления объектов
    virtual ~Publication() {}
};
class Book : public Publication {
private:
    int pages;
public:
    Book() : pages(0) {}

    void getdata() override {
        Publication::getdata(); // Вызов метода базового класса
        cout << "Введите количество страниц: ";
        cin >> pages;
        cin.ignore();
    }
    void putdata() const override {
        Publication::putdata(); // Вызов метода базового класса
        cout << "Количество страниц: " << pages << endl;
    }
};
class Type : public Publication {
private:
    float recordingTime; // время записи в минутах
public:
    Type() : recordingTime(0.0f) {}
    void getdata() override {
        Publication::getdata(); // Вызов метода базового класса
        cout << "Введите время записи (в минутах): ";
        cin >> recordingTime;
        cin.ignore();
    }

    void putdata() const override {
        Publication::putdata(); // Вызов метода базового класса
        cout << "Время записи: " << recordingTime << " минут" << endl;
    }
};
// Демонстрация использования классов
int main() {
    cout << "=== Демонстрация работы с книгами ===" << endl;
    Book book;
    book.getdata();
    cout << "\nИнформация о книге:" << endl;
    book.putdata();

    cout << "\n=== Демонстрация работы с аудиозаписями ===" << endl;
    Type audioBook;
    audioBook.getdata();
    cout << "\nИнформация об аудиозаписи:" << endl;
    audioBook.putdata();
    return 0;
}
