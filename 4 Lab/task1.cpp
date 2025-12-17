#include <iostream>
#include <string>
#include <stdexcept>
#include <cmath>

using namespace std;

// ================== IERARHIYA KLASSOV OSHIBOK ==================

// Bazovyy klass oshibki
class ProgramError {
protected:
    string errorName;
public:
    ProgramError(const string& name) : errorName(name) {}
    virtual void display() const {
        cout << "Oshibka programmy: " << errorName << endl;
    }
    virtual ~ProgramError() {}
};

// Proizvodnye klassy oshibok
class InsufficientPrivilegesError : public ProgramError {
public:
    InsufficientPrivilegesError() : ProgramError("Nedostatochno privilegiy") {}
};

class ConversionError : public ProgramError {
public:
    ConversionError() : ProgramError("Oshibka preobrazovaniya") {}
};

class ValueConversionError : public ProgramError {
public:
    ValueConversionError() : ProgramError("Nevmozhnno preobrazovat znacheniye") {}
};

class InterfaceCastError : public ProgramError {
public:
    InterfaceCastError() : ProgramError("Nevmozhnno privedi k interfeysu") {}
};

// ================== SHABLONNYI KLASS ==================

template <typename T>
class PointerArray {
private:
    T** items;       // massiv ukazateley
    int capacity;    // vmestimost

public:
    // Konstruktor
    PointerArray(int size) {
        if (size <= 0) {
            throw domain_error("Razmer massiva dolzhen byt' polozhitel'nym chislom");
        }
        capacity = size;
        items = new T * [size];
        for (int i = 0; i < size; i++) {
            items[i] = nullptr;
        }
    }

    // Destuktor
    ~PointerArray() {
        for (int i = 0; i < capacity; i++) {
            delete items[i];
        }
        delete[] items;
    }

    // Peregruzka operatora []
    T*& operator[](int index) {
        if (index < 0 || index >= capacity) {
            throw domain_error("Indeks " + to_string(index) + " ne opredelen dlya massiva razmerom " + to_string(capacity));
        }
        return items[index];
    }

    // Poluchenie razmera
    int size() const {
        return capacity;
    }
};

// ================== DOPOLNITEL'NAYA FUNKTSIYA S DOMAIN_ERROR ==================

// Funktsiya dlya vychisleniya kvadratnogo kornya s proverkoy argumenta
double safeSqrt(double value) {
    if (value < 0) {
        throw domain_error("Kvadratnyy korn' ne opredelen dlya otritsatel'nogo znacheniya: " + to_string(value));
    }
    return sqrt(value);
}

// ================== TESTIROVANIYE ==================

int main() {
    // Ustanavlivaem lokal' dlya korrektnogo otobrazheniya russkikh simvolov
    setlocale(LC_ALL, "ru_RU.UTF-8");

    cout << "=== Laboratornaya rabota №4: Rabota s shablonami i isklyucheniyami ===" << endl;
    cout << "=== Variant 6: Ierarkhiya oshibok programmy ===" << endl << endl;

    try {
        // 1. Demonstratsiya s ierarkhiyey oshibok
        cout << "1. Demonstratsiya s ierarkhiyey oshibok:" << endl;
        PointerArray<ProgramError> errors(4);

        errors[0] = new InsufficientPrivilegesError();
        errors[1] = new ConversionError();
        errors[2] = new ValueConversionError();
        errors[3] = new InterfaceCastError();

        for (int i = 0; i < errors.size(); i++) {
            if (errors[i] != nullptr) {
                errors[i]->display();
            }
        }

        // 2. Demonstratsiya s drugim tipom (int)
        cout << "\n2. Demonstratsiya s tipom int:" << endl;
        PointerArray<int> numbers(3);

        numbers[0] = new int(100);
        numbers[1] = new int(200);
        numbers[2] = new int(300);

        for (int i = 0; i < numbers.size(); i++) {
            if (numbers[i] != nullptr) {
                cout << "Element [" << i << "] = " << *numbers[i] << endl;
            }
        }

    }
    catch (const domain_error& e) {
        cout << "Domain error: " << e.what() << endl;
    }
    catch (const exception& e) {
        cout << "Obshchaya oshibka: " << e.what() << endl;
    }

    return 0;
}
