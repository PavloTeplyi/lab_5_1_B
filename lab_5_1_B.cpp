#include "Matrix.h"
#include <windows.h>

#pragma pack(push, 1)
struct MatrixSize {
    int** m;
    int R, C;
};
#pragma pack(pop)

int main() {

    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    cout << "=== Тестування обробки винятків ===" << endl;

    // 1. Демонстрація власного винятку та ПЕРЕДАЧІ ЗА ВКАЗІВНИКОМ
    try {
        cout << "\nСпроба створити матрицю з від'ємним розміром (-2, 3)..." << endl;
        Matrix mBad(-2, 3);
    }
    catch (InvalidMatrixSizeError* e) { // Перехоплення за вказівником
        cerr << "ОБРОБЛЕНО ЗА ВКАЗІВНИКОМ: " << e->what() << endl;
        delete e; // Обов'язково звільняємо пам'ять!
    }

    // 2. Демонстрація стандартного винятку та ПЕРЕДАЧІ ЗА ЗНАЧЕННЯМ
    try {
        cout << "\nСпроба звернутися до неіснуючого елемента..." << endl;
        Matrix mNorm(2, 2);
        cout << "Елемент [5][5]: " << mNorm.GetElm(5, 5) << endl;
    }
    catch (std::out_of_range e) { // Перехоплення за значенням (як вимагає завдання)
        cerr << "ОБРОБЛЕНО ЗА ЗНАЧЕННЯМ: " << e.what() << endl;
    }

    // 3. Демонстрація винятку-нащадка та ПЕРЕДАЧІ ЗА ПОСИЛАННЯМ
    try {
        cout << "\nСпроба додати матриці різних розмірів..." << endl;
        Matrix mA(2, 2);
        Matrix mB(3, 3);
        Matrix mC = mA + mB;
    }
    catch (const WrongDimensionsError& e) { // Перехоплення за посиланням
        cerr << "ОБРОБЛЕНО ЗА ПОСИЛАННЯМ: " << e.what() << endl;
    }

    cout << "\n=== Основний блок коду з вашого main ===" << endl;
    try {
        Matrix m1(3, 3);
        m1.operator++();

        Matrix m2;
        cout << "\nВведіть матрицю m2:" << endl;
        cin >> m2;

        Matrix mSum = m1 + m2;
        cout << "\nM1:" << endl << m1;
        cout << "M2:" << endl << m2;
        cout << "M1 + M2:" << endl << mSum;

        Matrix arr[2] = { Matrix(3, 3), Matrix(3, 3) };

        cout << "Sizeof(Matrix): " << sizeof(Matrix) << endl;
        cout << "Sizeof(Matrix pack 1): " << sizeof(MatrixSize) << endl;
    }
    catch (InvalidMatrixSizeError* e) {
        cerr << "Помилка при введенні: " << e->what() << endl;
        delete e;
    }
    catch (const WrongDimensionsError& e) {
        cerr << "Помилка математичної операції: " << e.what() << endl;
    }
    catch (...) {
        cerr << "Невідома помилка!" << endl;
    }

    return 0;
}