cat > main.cpp << "EOF"
#include <iostream>
#include <map>
#include <vector>
#include <string>
#include <windows.h>
#include "Violation.h"
#include "Database.h"

using namespace std;

// Реалізація функцій
void addViolation(Database& db, const string& plate, const Violation& v) {
    db[plate].push_back(v);
    cout << "Правопорушення додано для автомобіля " << plate << endl;
}

void printAll(const Database& db) {
    if (db.empty()) {
        cout << "База даних порожня.\n";
        return;
    }
    cout << "\n=== ПОВНА РОЗДРУКІВКА БАЗИ ===\n";
    for (const auto& entry : db) {
        cout << "Автомобіль: " << entry.first << endl;
        for (size_t i = 0; i < entry.second.size(); ++i) {
            cout << "  " << i + 1 << ". " << entry.second[i] << endl;
        }
        cout << "---------------------------------\n";
    }
}

void printByPlate(const Database& db, const string& plate) {
    auto it = db.find(plate);
    if (it == db.end()) {
        cout << "Автомобіль з номером " << plate << " не знайдено.\n";
        return;
    }
    cout << "\n=== ШТРАФИ ДЛЯ АВТОМОБІЛЯ " << plate << " ===\n";
    const auto& violations = it->second;
    for (size_t i = 0; i < violations.size(); ++i) {
        cout << "  " << i + 1 << ". " << violations[i] << endl;
    }
    double total = 0;
    for (const auto& v : violations) total += v.amount;
    cout << "Загальна сума штрафів: " << fixed << setprecision(2) << total << " грн\n";
}

double totalFineByPlate(const Database& db, const string& plate) {
    auto it = db.find(plate);
    if (it == db.end()) return 0;
    double sum = 0;
    for (const auto& v : it->second) sum += v.amount;
    return sum;
}

void payFine(Database& db, const string& plate, int index) {
    auto it = db.find(plate);
    if (it == db.end()) {
        cout << "Автомобіль не знайдено.\n";
        return;
    }
    if (index < 1 || index >(int)it->second.size()) {
        cout << "Невірний індекс правопорушення.\n";
        return;
    }
    it->second.erase(it->second.begin() + (index - 1));
    cout << "Штраф оплачено (видалено зі списку).\n";
    if (it->second.empty()) {
        db.erase(it);
        cout << "У автомобіля більше немає правопорушень, запис видалено.\n";
    }
}

void searchByDateRange(const Database& db, const string& startDate, const string& endDate) {
    bool found = false;
    cout << "\n=== ПОШУК ПРАВОПОРУШЕНЬ ЗА ПЕРІОД " << startDate << " – " << endDate << " ===\n";
    for (const auto& entry : db) {
        for (const auto& v : entry.second) {
            if (v.date >= startDate && v.date <= endDate) {
                cout << "Авто: " << entry.first << " | " << v << endl;
                found = true;
            }
        }
    }
    if (!found) cout << "Правопорушень за вказаний період не знайдено.\n";
}

// Головна функція
int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    Database db;
    int choice;
    string plate, date, desc, startDate, endDate;
    double amount;
    int index;

    do {
        cout << "\n========== БАЗА ШТРАФНИХ КВИТАНЦІЙ ==========\n";
        cout << "1. Додати правопорушення\n";
        cout << "2. Повна роздруківка бази\n";
        cout << "3. Роздруківка за номером авто\n";
        cout << "4. Сумарна сума штрафів за номером\n";
        cout << "5. Оплатити штраф (видалити)\n";
        cout << "6. Пошук правопорушень за періодом дат\n";
        cout << "0. Вихід\n";
        cout << "Ваш вибір: ";
        cin >> choice;
        cin.ignore();

        switch (choice) {
        case 1: {
            cout << "Номер автомобіля: ";
            getline(cin, plate);
            cout << "Дата (YYYY-MM-DD): ";
            getline(cin, date);
            cout << "Опис правопорушення: ";
            getline(cin, desc);
            cout << "Сума штрафу: ";
            cin >> amount;
            cin.ignore();
            addViolation(db, plate, Violation{ date, desc, amount });
            break;
        }
        case 2:
            printAll(db);
            break;
        case 3:
            cout << "Номер автомобіля: ";
            getline(cin, plate);
            printByPlate(db, plate);
            break;
        case 4:
            cout << "Номер автомобіля: ";
            getline(cin, plate);
            cout << "Загальна сума: " << fixed << setprecision(2)
                << totalFineByPlate(db, plate) << " грн\n";
            break;
        case 5:
            cout << "Номер автомобіля: ";
            getline(cin, plate);
            printByPlate(db, plate); // показати індекси
            if (db.find(plate) != db.end()) {
                cout << "Введіть номер правопорушення для оплати: ";
                cin >> index;
                cin.ignore();
                payFine(db, plate, index);
            }
            break;
        case 6:
            cout << "Початкова дата (YYYY-MM-DD): ";
            getline(cin, startDate);
            cout << "Кінцева дата (YYYY-MM-DD): ";
            getline(cin, endDate);
            searchByDateRange(db, startDate, endDate);
            break;
        case 0:
            cout << "Програма завершена.\n";
            break;
        default:
            cout << "Невірний вибір.\n";
        }
    } while (choice != 0);

    return 0;
}
EOF