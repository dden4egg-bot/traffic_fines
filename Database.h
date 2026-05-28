#pragma once
cat > Database.h << "EOF"
#ifndef DATABASE_H
#define DATABASE_H

#include <map>
#include <vector>
#include "Violation.h"

using Database = map<string, vector<Violation>>;

void addViolation(Database& db, const string& plate, const Violation& v);
void printAll(const Database& db);
void printByPlate(const Database& db, const string& plate);
double totalFineByPlate(const Database& db, const string& plate);
void payFine(Database& db, const string& plate, int index); // видалення за індексом
void searchByDateRange(const Database& db, const string& startDate, const string& endDate);

#endif
EOF