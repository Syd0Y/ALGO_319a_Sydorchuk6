#include <iostream>
#include <limits>
#include <string>
#include <cmath>

using namespace std;

// Максимальний розмір масиву згідно з методичними вказівками
const int MAX_N = 50;

// ============================================================================
// ДОПОМІЖНІ ФУНКЦІЇ ВВЕДЕННЯ ТА ВИВЕДЕННЯ
// ============================================================================

// Функція для безпечного введення цілого числа у заданому діапазоні
int input_int_range(const string& prompt, int min_val, int max_val) {
    int value;
    while (true) {
        cout << prompt;
        cin >> value;
        if (cin.fail() || value < min_val || value > max_val) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Помилка! Введіть ціле число від " << min_val << " до " << max_val << ".\n";
        } else {
            return value;
        }
    }
}

// Функція для безпечного введення будь-якого цілого числа
int input_int(const string& prompt) {
    int value;
    while (true) {
        cout << prompt;
        cin >> value;
        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Помилка! Введіть коректне ціле число.\n";
        } else {
            return value;
        }
    }
}

// Функція для введення цілого числа, відмінного від нуля (для Array25)
int input_nonzero_int(const string& prompt) {
    int value;
    while (true) {
        value = input_int(prompt);
        if (value == 0) {
            cout << "Помилка! Елемент масиву не може дорівнювати 0.\n";
        } else {
            return value;
        }
    }
}

// Функція введення масиву цілих чисел з параметрами
void input_array(int arr[MAX_N], int& n, int min_n, bool nonzero_only) {
    n = input_int_range("Введіть кількість елементів масиву (" + to_string(min_n) + ".." + to_string(MAX_N) + "): ", min_n, MAX_N);
    for (int i = 0; i < n; i++) {
        string prompt = "Елемент [" + to_string(i + 1) + "]: ";
        if (nonzero_only) {
            arr[i] = input_nonzero_int(prompt);
        } else {
            arr[i] = input_int(prompt);
        }
    }
}

// Функція виведення масиву у консоль в один рядок
void output_array(const int arr[MAX_N], int n, const string& message) {
    cout << message;
    for (int i = 0; i < n; i++) {
        cout << arr[i] << " ";
    }
    cout << endl;
}

// ============================================================================
// ЗАВДАННЯ 1: Array25 (Перевірка на геометричну прогресію)
// ============================================================================

// Функція аналізу масиву: повертає знаменник прогресії або 0, якщо прогресії немає.
// Оскільки елементи цілі, знаменник q також може бути дробовим (наприклад, 0.5),
// тому використовуємо тип double для точності перевірки.
double check_geometric_progression(const int arr[MAX_N], int n) {
    // Обчислюємо потенційний знаменник за першими двома елементами
    double q = static_cast<double>(arr[1]) / arr[0];

    // Перевіряємо відношення всіх наступних сусідніх пар елементів.
    // Використовуємо перехресне множення (arr[i] * arr[0] == arr[i-1] * arr[1]),
    // щоб уникнути похибок округлення чисел з плаваючою комою!
    for (int i = 2; i < n; i++) {
        if (static_cast<long long>(arr[i]) * arr[0] != static_cast<long long>(arr[i - 1]) * arr[1]) {
            return 0.0; // Прогресія порушена
        }
    }
    return q;
}

// Функція без параметрів для виконання Завдання 1
void task_array25() {
    cout << "\n--- Завдання 1 (Array25) ---\n";
    int arr[MAX_N];
    int n;

    // Введення масиву ненульових цілих чисел (розмір від 2 до 50)
    input_array(arr, n, 2, true);

    // Виведення початкового масиву
    output_array(arr, n, "Заданий масив: ");

    // Аналіз та виведення результату
    double q = check_geometric_progression(arr, n);
    if (q != 0.0) {
        cout << "Елементи утворюють геометричну прогресію. Знаменник q = " << q << endl;
    } else {
        cout << "Результат: 0 (елементи не утворюють геометричну прогресію)" << endl;
    }
}

// ============================================================================
// ЗАВДАННЯ 2: Array94 (Видалення елементів з непарними номерами)
// ============================================================================

// Функція перетворення масиву (без умовного оператора if та допоміжних масивів).
// Елементи з непарними порядковими номерами (1, 3, 5...) мають індекси (0, 2, 4...).
// Отже, ми залишаємо елементи з індексами (1, 3, 5...) і зсуваємо їх на початок.
void remove_odd_positions(int arr[MAX_N], int& n) {
    int new_n = 0; // Новий розмір масиву (індекс запису)
    for (int i = 1; i < n; i += 2) {
        arr[new_n] = arr[i];
        new_n++;
    }
    n = new_n; // Оновлюємо фактичний розмір масиву
}

// Функція без параметрів для виконання Завдання 2
void task_array94() {
    cout << "\n--- Завдання 2 (Array94) ---\n";
    int arr[MAX_N];
    int n;

    // Введення масиву цілих чисел (за умовою N > 2, тому мінімум 3)
    input_array(arr, n, 3, false);

    // Виведення початкового масиву
    output_array(arr, n, "Початковий масив: ");

    // Перетворення масиву
    remove_odd_positions(arr, n);

    // Виведення зміненого масиву
    output_array(arr, n, "Змінений масив (після видалення елементів 1, 3, ...): ");
}

// ============================================================================
// ЗАВДАННЯ 3: Головна функція з багаторазовим вибором
// ============================================================================

int main() {
    // Налаштування кодування для коректного відображення кирилиці (за потреби в Windows)
    setlocale(LC_ALL, "");

    int choice;
    do {
        cout << "\n================ МЕНЮ ================\n";
        cout << "1. Завдання 1 (Array25 - геометрична прогресія)\n";
        cout << "2. Завдання 2 (Array94 - видалення непарних номерів)\n";
        cout << "0. Вихід з програми\n";
        cout << "======================================\n";

        choice = input_int_range("Оберіть пункт меню: ", 0, 2);

        switch (choice) {
            case 1:
                task_array25();
                break;
            case 2:
                task_array94();
                break;
            case 0:
                cout << "Роботу завершено.\n";
                break;
        }
    } while (choice != 0);

    return 0;
}