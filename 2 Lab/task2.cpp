#include <iostream>
#include <string>
using namespace std;
// Класс для хранения данных о продажах
class Sales {
protected:
    float sales[3]; // продажи за последние 3 месяца
public:
    Sales() {
        for (int i = 0; i < 3; i++) {
            sales[i] = 0.0f;
        }
    }
    // Метод для ввода данных о продажах
    virtual void getSalesData() {
        cout << "Введите стоимость продаж за последние 3 месяца:" << endl;
        for (int i = 0; i < 3; i++) {
            cout << "Месяц " << i + 1 << ": ";
            cin >> sales[i];
        }
        cin.ignore(); // Очистка буфера после ввода чисел
    }
    // Метод для вывода данных о продажах
    virtual void putSalesData() const {
        cout << "Продажи за последние 3 месяца:" << endl;
        for (int i = 0; i < 3; i++) {
            cout << "  Месяц " << i + 1 << ": " << sales[i] << " руб." << endl;
        }
    }
    virtual ~Sales() {}
};
class Publication {
protected:
    string title;
    float price;
public:
    Publication() : title(""), price(0.0f) {}
    virtual void getdata() {
        cout << "Введите название: ";
        getline(cin, title);
        cout << "Введите цену: ";
        cin >> price;
        cin.ignore();
    }
    virtual void putdata() const {
        cout << "Название: " << title << endl;
        cout << "Цена: " << price << " руб." << endl;
    }
    virtual ~Publication() {}
};
// Множественное наследование: Book наследуется от Publication и Sales
class Book : public Publication, public Sales {
private:
    int pages;

public:
    Book() : pages(0) {}

    void getdata() override {
        Publication::getdata(); // Ввод данных публикации
        cout << "Введите количество страниц: ";
        cin >> pages;
        cin.ignore();
        Sales::getSalesData(); // Ввод данных о продажах
    }
    void putdata() const override {
        Publication::putdata(); // Вывод данных публикации
        cout << "Количество страниц: " << pages << endl;
        Sales::putSalesData(); // Вывод данных о продажах
    }
};

// Множественное наследование: Type наследуется от Publication и Sales
class Type : public Publication, public Sales {
private:
    float recordingTime; // время записи в минутах

public:
    Type() : recordingTime(0.0f) {}

    void getdata() override {
        Publication::getdata(); // Ввод данных публикации
        cout << "Введите время записи (в минутах): ";
        cin >> recordingTime;
        cin.ignore();
        Sales::getSalesData(); // Ввод данных о продажах
    }

    void putdata() const override {
        Publication::putdata(); // Вывод данных публикации
        cout << "Время записи: " << recordingTime << " минут" << endl;
        Sales::putSalesData(); // Вывод данных о продажах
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
