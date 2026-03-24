#include <iostream>
#include <string>
#include <algorithm>
#include <iomanip>
#include <Windows.h>

using namespace std;

struct Store {
    int id;                 // № п/п
    string type;            // Тип магазину (гастроном, універмаг, аптека)
    string ownership;       // Державний чи приватний
    string ownerLastName;   // Прізвище власника
    double area;            // Загальна площа
    string street;          // Адреса (вулиця)
};

// ==================== БАЗОВИЙ КЛАС ====================
class StoreBase {
protected:
    Store* stores;
    int size;

public:

    StoreBase() : stores(nullptr), size(0) {}

    StoreBase(int n) : size(n) {
        stores = new Store[size];
    }

    StoreBase(const StoreBase& other) : size(other.size) {
        stores = new Store[size];
        for (int i = 0; i < size; i++) {
            stores[i] = other.stores[i];
        }
        cout << "Конструктор копіювання базового класу викликано" << endl;
    }

    virtual ~StoreBase() {
        delete[] stores;
    }

    StoreBase& operator=(const StoreBase& other) {
        if (this != &other) {
            delete[] stores;
            size = other.size;
            stores = new Store[size];
            for (int i = 0; i < size; i++) {
                stores[i] = other.stores[i];
            }
        }
        return *this;
    }

    void inputStores() {
        for (int i = 0; i < size; i++) {
            cout << "\n--- Магазин " << i + 1 << " ---" << endl;
            stores[i].id = i + 1;

            cout << "Тип магазину (гастроном/універмаг/аптека): ";
            cin >> stores[i].type;

            cout << "Форма власності (державний/приватний): ";
            cin >> stores[i].ownership;

            cout << "Прізвище власника: ";
            cin >> stores[i].ownerLastName;

            cout << "Загальна площа (кв.м): ";
            cin >> stores[i].area;

            cout << "Адреса (вулиця): ";
            cin.ignore();
            getline(cin, stores[i].street);
        }
    }

    void display() const {
        cout << "\n";
        cout << "+------+----------------+-------------+----------------------+----------+-------------------+\n";
        cout << "| № п/п| Тип магазину   | Власність   | Прізвище власника    | Площа    | Адреса            |\n";
        cout << "+------+----------------+-------------+----------------------+----------+-------------------+\n";

        for (int i = 0; i < size; i++) {
            cout << "| " << setw(4) << stores[i].id << " | "
                << setw(14) << stores[i].type << " | "
                << setw(11) << stores[i].ownership << " | "
                << setw(20) << stores[i].ownerLastName << " | "
                << setw(8) << fixed << setprecision(1) << stores[i].area << " | "
                << setw(17) << stores[i].street << " |\n";
        }

        cout << "+------+----------------+-------------+----------------------+----------+-------------------+\n";
    }

    void display(const string& title) const {
        cout << "\n========== " << title << " ==========" << endl;
        display();
    }

    void displayAsLines() const {
        cout << "\n========== СПИСОК МАГАЗИНІВ ==========\n";
        for (int i = 0; i < size; i++) {
            cout << "----------------------------------------\n";
            cout << "Магазин №" << stores[i].id << ":\n";
            cout << "  Тип магазину:        " << stores[i].type << endl;
            cout << "  Форма власності:      " << stores[i].ownership << endl;
            cout << "  Прізвище власника:    " << stores[i].ownerLastName << endl;
            cout << "  Загальна площа:       " << fixed << setprecision(1) << stores[i].area << " кв.м" << endl;
            cout << "  Адреса (вулиця):      " << stores[i].street << endl;
        }
        cout << "----------------------------------------\n";
    }

    void findPrivatePharmacies() const {
        cout << "\n========== Адреси приватних аптек ==========\n";
        bool found = false;
        for (int i = 0; i < size; i++) {
            if (stores[i].type == "аптека" && stores[i].ownership == "приватний") {
                cout << "  • " << stores[i].street << endl;
                found = true;
            }
        }
        if (!found) {
            cout << "  Приватних аптек не знайдено.\n";
        }
    }

    void findPrivatePharmacies(bool fullInfo) const {
        cout << "\n========== Приватні аптеки ==========\n";
        bool found = false;
        for (int i = 0; i < size; i++) {
            if (stores[i].type == "аптека" && stores[i].ownership == "приватний") {
                found = true;
                if (fullInfo) {
                    cout << "  №" << stores[i].id << endl;
                    cout << "    Власник: " << stores[i].ownerLastName << endl;
                    cout << "    Адреса:  " << stores[i].street << endl;
                    cout << "    Площа:   " << fixed << setprecision(1) << stores[i].area << " кв.м\n";
                    cout << "  -------------------------\n";
                }
                else {
                    cout << "  • " << stores[i].street << endl;
                }
            }
        }
        if (!found) {
            cout << "  Приватних аптек не знайдено.\n";
        }
    }

    void demonstrateExplicitCast() const {
        cout << "\n========== Явне перетворення типів ==========\n";
        for (int i = 0; i < size; i++) {
            int areaAsInt = static_cast<int>(stores[i].area);
            cout << "  Магазин: " << stores[i].type
                << ", площа (ціле число): " << areaAsInt << " кв.м" << endl;

            const char* streetPtr = reinterpret_cast<const char*>(stores[i].street.c_str());
            cout << "    Адреса (C-рядок): " << streetPtr << endl;
        }
    }

    int getSize() const { return size; }
};

// ==================== ПОХІДНИЙ КЛАС ====================
class StoreSortable : public StoreBase {
public:

    using StoreBase::StoreBase;

    StoreSortable(const StoreSortable& other) : StoreBase(other) {
        cout << "Конструктор копіювання похідного класу викликано" << endl;
    }

    StoreSortable& operator=(const StoreSortable& other) {
        if (this != &other) {
            StoreBase::operator=(other);
            cout << "Оператор присвоєння похідного класу викликано" << endl;
        }
        return *this;
    }

    ~StoreSortable() {}

    void sortByOwnerLastName() {
        for (int i = 0; i < size - 1; i++) {
            for (int j = 0; j < size - i - 1; j++) {
                if (stores[j].ownerLastName > stores[j + 1].ownerLastName) {
                    swap(stores[j], stores[j + 1]);
                }
            }
        }
        cout << "\nСортування за прізвищем власника виконано." << endl;
    }

    void sortByType() {
        for (int i = 0; i < size - 1; i++) {
            for (int j = 0; j < size - i - 1; j++) {
                if (stores[j].type > stores[j + 1].type) {
                    swap(stores[j], stores[j + 1]);
                }
            }
        }
        cout << "\nСортування за типом магазину виконано." << endl;
    }

    void sortByArea() {
        for (int i = 0; i < size - 1; i++) {
            for (int j = 0; j < size - i - 1; j++) {
                if (stores[j].area > stores[j + 1].area) {
                    swap(stores[j], stores[j + 1]);
                }
            }
        }
        cout << "\nСортування за площею виконано." << endl;
    }

    void sortByStreet() {
        for (int i = 0; i < size - 1; i++) {
            for (int j = 0; j < size - i - 1; j++) {
                if (stores[j].street > stores[j + 1].street) {
                    swap(stores[j], stores[j + 1]);
                }
            }
        }
        cout << "\nСортування за адресою виконано." << endl;
    }
};

// ==================== ГОЛОВНА ФУНКЦІЯ ====================
int main() {

    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    int n;
    cout << "Введіть кількість магазинів: ";
    cin >> n;

    StoreSortable stores1(n);
    stores1.inputStores();

    stores1.display("Всі магазини (таблиця)");

    stores1.displayAsLines();

    stores1.sortByOwnerLastName();
    stores1.display("Після сортування за прізвищем власника");

    stores1.sortByType();
    stores1.display("Після сортування за типом магазину");

    stores1.sortByArea();
    stores1.display("Після сортування за площею");

    stores1.sortByStreet();
    stores1.display("Після сортування за адресою");

    cout << "\n========== ДЕМОНСТРАЦІЯ КОНСТРУКТОРА КОПІЮВАННЯ ==========" << endl;
    StoreSortable stores2 = stores1;
    stores2.display("Скопійований масив магазинів");

    stores1.findPrivatePharmacies();
    stores1.findPrivatePharmacies(true);

    stores1.demonstrateExplicitCast();

    return 0;
}