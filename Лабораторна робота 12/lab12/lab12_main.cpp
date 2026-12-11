#include <iostream>
#include <string>
#include <windows.h> // для SetConsoleOutputCP

using namespace std;

// Функція для обчислення середнього значення мінімального та максимального двоцифрових чисел
double averageMinMaxTwoDigit(const int* arr, int size) {
    bool found = false;
    int minTwoDigit = 0, maxTwoDigit = 0;

    for (int i = 0; i < size; i++) {
        int x = arr[i];
        if (x >= 10 && x <= 99) { // двоцифрове позитивне число
            if (!found) {
                minTwoDigit = maxTwoDigit = x; // перше двоцифрове
                found = true;
            } else {
                if (x < minTwoDigit) minTwoDigit = x;
                if (x > maxTwoDigit) maxTwoDigit = x;
            }
        }
    }

    if (!found) {
        cout << "У масиві немає двоцифрових чисел!" << endl;
        return 0.0;
    }

    cout << "Мінімальне двоцифрове число: " << minTwoDigit << endl;
    cout << "Максимальне двоцифрове число: " << maxTwoDigit << endl;

    return (minTwoDigit + maxTwoDigit) / 2.0;
}

int main() {
    // Перемикаємо консоль у UTF-8
    SetConsoleOutputCP(CP_UTF8);

    cout << "Вводьте цілі числа (для завершення введіть 'end'):\n";

    int* arr = nullptr;
    int size = 0;

    while (true) {
        string input;
        cin >> input;

        if (input == "end" || input == "END")
            break;

        try {
            int num = stoi(input);
            // Розширюємо масив
            int* temp = new int[size + 1];
            for (int i = 0; i < size; i++)
                temp[i] = arr[i];
            temp[size] = num;

            delete[] arr;
            arr = temp;
            size++;
        } catch (...) {
            cout << "Введено нечислове значення! Спробуйте ще раз.\n";
        }
    }

    if (size == 0) {
        cout << "Жодного числа не введено!" << endl;
        return 0;
    }

    // Підрахунок кількості позитивних чисел, кратних 3
    int count = 0;
    for (int i = 0; i < size; i++) {
        if (arr[i] > 0 && arr[i] % 3 == 0)
            count++;
    }

    if (count == 0) {
        cout << "Немає позитивних чисел, кратних 3!" << endl;
        delete[] arr;
        return 0;
    }

    // Створення нового масиву з позитивних чисел, кратних 3
    int* posMult3 = new int[count];
    int index = 0;
    for (int i = 0; i < size; i++) {
        if (arr[i] > 0 && arr[i] % 3 == 0)
            posMult3[index++] = arr[i];
    }

    cout << "\nПозитивні числа, кратні 3: ";
    for (int i = 0; i < count; i++)
        cout << posMult3[i] << " ";
    cout << endl;

    // Обчислення середнього значення мінімального та максимального двоцифрових чисел
    double avg = averageMinMaxTwoDigit(posMult3, count);
    if (avg != 0.0) {
        cout << "Середнє значення мінімального та максимального двоцифрових чисел: " << avg << endl;
    } else {
        cout << "Середнє не можна обчислити, оскільки немає чисел у масиві!" << endl;
    }
    
    // Звільнення пам’яті
    delete[] arr;
    delete[] posMult3;

    return 0;
}