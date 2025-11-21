// File1.cpp
#include <iostream>
#include <iomanip>
#include "lift.hpp" // ТІЛЬКИ HPP!
#include <windows.h>
#include <locale>

using namespace std;

void clearScreen() {
#ifdef _WIN32
    system("cls");
#endif
}

void printLiftState(const Lift& lift) {
    cout << "---------------------------------\n";
    cout << "           СТАН ЛІФТА          \n";
    cout << "---------------------------------\n";
    cout << " Загальний стан: " << lift.GetGeneralStateName() << "\n";
    cout << " Стан двигуна:   " << lift.GetEngineStateName() << "\n";
    cout << " Стан дверей:    " << lift.GetDoorStateName() << "\n";
    cout << " Поточний поверх: " << lift.GetCurrentFloor() << "\n";
    cout << " Цільовий поверх: " << lift.GetTargetFloor() << "\n";
    cout << fixed << setprecision(1);
    cout << " Навантаження:   " << lift.GetCurrentLoad() << " кг\n";
    cout << "---------------------------------\n\n";
}

void printMenu() {
    cout << "         ПУЛЬТ КЕРУВАННЯ         \n";
    cout << "1. Старт виклику (на поверх)\n";
    cout << "2. Кінець виклику (прибуття)\n";
    cout << "3. Завантаження кабіни (вказати вагу)\n";
    cout << "4. Запуск (з кабіни на поверх)\n";
    cout << "5. Стоп (прибуття)\n";
    cout << "0. Скинути стан (Reset)\n";
    cout << "t. Тестування конструкторів\n";
    cout << "q. Вихід\n\n";
    cout << "Ваш вибір: ";
}

int main() {
    // Налаштування кодування для коректного відображення української мови
    setlocale(LC_ALL, "Ukrainian");
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    Lift myLift;  // Конструктор за замовчуванням
    char choice;

    do {
        clearScreen();
        printLiftState(myLift);
        printMenu();

        cin >> choice;

        int floor;
        double load;

        switch (choice) {
            case '1':
                cout << "Введіть цільовий поверх (1-24): ";
                cin >> floor;
                myLift.StartCall(floor);
                break;
            case '2':
                myLift.EndCall();
                break;
            case '3':
                cout << "Введіть навантаження (кг): ";
                cin >> load;
                myLift.LoadCabin(load);
                break;
            case '4':
                cout << "Введіть цільовий поверх (1-24): ";
                cin >> floor;
                myLift.Start(floor);
                break;
            case '5':
                myLift.Stop();
                break;
            case '0':
                myLift.Reset();
                break;
            case 't': case 'T': {
                clearScreen();
                cout << "=== ТЕСТУВАННЯ КОНСТРУКТОРІВ ===\n\n";

                cout << "1. Конструктор за замовчуванням:\n";
                Lift lift1;
                printLiftState(lift1);

                cout << "2. Конструктор ініціалізації (12 поверх, 180 кг):\n";
                Lift lift2(12, 180.0);
                printLiftState(lift2);

                cout << "3. Конструктор копіювання (копія lift2):\n";
                Lift lift3 = lift2;
                lift3.LoadCabin(50.0);     // змінюємо копію
                printLiftState(lift3);
                cout << "Оригінал lift2 не змінився:\n";
                printLiftState(lift2);

                cout << "\nНатисніть Enter для продовження...";
                cin.clear();
                cin.ignore(10000, '\n');
                cin.get();
                break;
            }
            case 'q': case 'Q':
                cout << "Завершення роботи.\n";
                break;
            default:
                cout << "Некоректний вибір. Натисніть Enter.\n";
                cin.clear();
                cin.ignore(10000, '\n');
                cin.get();
                break;
        }
    } while (choice != 'q' && choice != 'Q');

    return 0;
}
