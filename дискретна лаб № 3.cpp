#include <iostream>
#include <vector>
#include <cmath>
#include <limits>
#include <sstream>
#include <string>
#include <algorithm>

using namespace std;

// Перевірка, чи число є ступенем двійки
bool isPowerOfTwo(int x) {
    // x > 0 гарантує, що 0 не є степенем двійки
    return x > 0 && (x & (x - 1)) == 0;
}

// Функція для отримання назви змінної (X_A, X_B, ...)
string getVariableName(int varIndex) {
    // varIndex = 0 -> X_A, varIndex = 1 -> X_B, ...
    if (varIndex >= 0 && varIndex < 26) {
        return "X_" + string(1, 'A' + varIndex);
    }
    return "X_unk";
}

// Функція для форматування двійкового представлення числа
string formatBinary(int val, int bits) {
    if (bits == 0) return "";
    string binary = "";
    // Обхід бітів від найстаршого (MSB) до наймолодшого (LSB)
    for (int i = bits - 1; i >= 0; --i) {
        binary += ((val >> i) & 1) ? '1' : '0';
    }
    return binary;
}

int main() {
    vector<int> f; // Вектор значень функції (таблиця істинності)
    string line;

    // --- БЛОК ЗЧИТУВАННЯ ТА ВАЛІДАЦІЇ ---
    while (true) {
        f.clear();
        cout << "Enter the truth table values (only 0 or 1), separated by space:\n";
        getline(cin, line);
        stringstream ss(line);
        int value;
        bool validInput = true;

        while (ss >> value) {
            if (value != 0 && value != 1) {
                cout << "Invalid input! Enter only 0 or 1.\n";
                validInput = false;
                break;
            }
            f.push_back(value);
        }

        if (!validInput || f.empty()) {
            cout << "Please try again.\n\n";
            continue;
        }

        int size = f.size();

        // Перевірка для n >= 1
        if (size < 2) {
            cout << "Error: Analysis requires at least 2 values (n >= 1) to determine variable essentiality. Try again.\n\n";
            continue;
        }

        if (!isPowerOfTwo(size)) {
            cout << "Error: the number of values (" << size << ") is not a power of 2. Try again.\n\n";
            continue;
        }

        break; // Всі перевірки пройдено
    }

    int size = f.size();
    // Обчислення кількості змінних: n = log2(N)
    int n = round(log2(size)); // Використовуємо round для більшої точності

    // --- БЛОК АНАЛІЗУ ІСТОТНОСТІ ЗМІННИХ ---
    cout << "\n============================================================";
    cout << "\nANALYSIS OF ESSENTIAL AND NON-ESSENTIAL VARIABLES (n=" << n << "):\n";
    cout << "Convention: " << getVariableName(0) << " is the Most Significant Bit (MSB).\n";
    cout << "============================================================\n";

    // Цикл 1: Перебір кожної змінної X_A, X_B, ...
    // var: внутрішній індекс змінної (0 - для X_A, 1 - для X_B, ...)
    for (int var = 0; var < n; var++) {
        string varName = getVariableName(var);
        bool isEssential = false;
        int proofMask = -1, proofFlippedMask = -1; // Зберігання індексів для доказу

        // Цикл 2: Перебір усіх можливих комбінацій інших змінних (всіх рядків)
        for (int mask = 0; mask < size; mask++) {
            // (1 << (n - 1 - var)) генерує маску для біта, що відповідає поточній змінній X_i
            // (n - 1 - var) перетворює індекс 0, 1, 2, ... у позицію біта MSB (найстаршого біта)
            int bitPosition = n - 1 - var; // Позиція біта (0 - LSB, n-1 - MSB)
            int flipMask = (1 << bitPosition);

            // flippedMask відрізняється від mask лише бітом X_i.
            // Це гарантує, що всі інші змінні фіксовані.
            int flippedMask = mask ^ flipMask;

            // Перевірка:
            // 1. mask < flippedMask: Уникаємо подвійної перевірки пар.
            // 2. f[mask] != f[flippedMask]: Знайдено доказ! Зміна X_i призвела до зміни F.
            if (mask < flippedMask && f[mask] != f[flippedMask]) {
                isEssential = true;
                proofMask = mask;
                proofFlippedMask = flippedMask;
                break; // Доказ знайдено - зупиняємо внутрішній цикл
            }
        }

        // --- ВИВЕДЕННЯ РЕЗУЛЬТАТУ ТА ДОКАЗУ ---
        cout << varName << ": ";

        if (isEssential) {
            string binaryMask = formatBinary(proofMask, n);
            string binaryFlippedMask = formatBinary(proofFlippedMask, n);

            cout << "ESSENTIAL (Істотна)\n";
            cout << "  --> PROOF: Function flips value when " << varName << " changes.\n";
            cout << "      Set 1: " << binaryMask << " -> F = " << f[proofMask] << "\n";
            cout << "      Set 2: " << binaryFlippedMask << " -> F = " << f[proofFlippedMask] << "\n";
        }
        else {
            cout << "NON-ESSENTIAL (Неістотна)\n";
            cout << "  --> REASON: Changing " << varName << " never changes the function value F.\n";
        }
        cout << "------------------------------------------------------------\n";
    }

    return 0;
}