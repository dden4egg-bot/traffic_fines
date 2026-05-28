#pragma once
cat > Violation.h << "EOF"
#ifndef VIOLATION_H
#define VIOLATION_H

#include <iostream>
#include <string>
#include <iomanip>
using namespace std;

struct Violation {
    string date;    // формат YYYY-MM-DD
    string description;
    double amount;

    // Для виведення
    friend ostream& operator<<(ostream& os, const Violation& v) {
        os << "   Дата: " << v.date
            << " | Опис: " << setw(25) << left << v.description
            << " | Сума: " << fixed << setprecision(2) << v.amount << " грн";
        return os;
    }
};

#endif
EOF