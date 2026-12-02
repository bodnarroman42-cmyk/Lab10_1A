#include <iostream>
#include <iomanip>
#include <string>
#include <windows.h>
#include <clocale>
using namespace std;

// Перелік спеціальностей
enum Specialnist {
    KN,   // Комп'ютерні науки
    INF,  // Інформатика
    ME,   // Математика та економіка
    FI,   // Фізика та інформатика
    TN    // Трудове навчання
};

// Структура даних про студента (Рівень А)
struct Student {
    string prizv;
    int kurs;
    Specialnist spec;
    int fizyka;
    int matematika;
    int informatyka;
};

// Прототипи функцій
string SpecToStr(Specialnist s);
void Create(Student* p, const int N);
void Print(const Student* p, const int N);
int CountWithoutThrees(const Student* p, const int N);
double PercentAvgLessThan4(const Student* p, const int N);

int main() {
    setlocale(LC_ALL, "ukr");
    // Оголошення змінних на початку функції
    int N;
    Student* p;
    int withoutThreesCount;
    double percentLess4;

    // Налаштування кирилиці в консолі
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    // Введення кількості студентів
    cout << "Введіть кількість студентів: ";
    while (!(cin >> N) || N <= 0) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Помилка! Введіть додатне ціле число: ";
    }

    // Створення динамічного масиву структур
    p = new Student[N];

    // Формування та вивід таблиці
    Create(p, N);
    Print(p, N);

    // 1. Обчислення кількості студентів без трійок
    withoutThreesCount = CountWithoutThrees(p, N);
    cout << "1. Кількість студентів, які вчаться без трійок (на 'відмінно' і 'добре'): "
        << withoutThreesCount << "\n";

    // 2. Обчислення проценту студентів із середнім балом < 4
    percentLess4 = PercentAvgLessThan4(p, N);
    cout << "2. Процент студентів, у яких середній бал менший за 4: "
        << fixed << setprecision(2) << percentLess4 << "%\n";

    // Звільнення пам'яті
    delete[] p;
    return 0;
}

// Перетворення переліку спеціальності у рядок
string SpecToStr(Specialnist s) {
    // Оголошення змінних на початку функції
    string res;

    switch (s) {
    case KN:  res = "КН"; break;
    case INF: res = "ІНФ"; break;
    case ME:  res = "МЕ"; break;
    case FI:  res = "ФІ"; break;
    case TN:  res = "ТН"; break;
    default:  res = "Невідомо"; break;
    }
    return res;
}

// Заповнення масиву структур даними з клавіатури
void Create(Student* p, const int N) {
    // Оголошення змінних на початку функції
    int i;
    int ispec;

    cin.ignore(10000, '\n');
    for (i = 0; i < N; i++) {
        cout << "Студент № " << i + 1 << ":\n";

        cout << " прізвище: ";
        getline(cin, p[i].prizv);

        cout << " курс (1..6): ";
        while (!(cin >> p[i].kurs) || p[i].kurs < 1 || p[i].kurs > 6) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << " Помилка! Введіть курс (1..6): ";
        }

        cout << " спеціальність (0 - КН, 1 - ІНФ, 2 - МЕ, 3 - ФІ, 4 - ТН): ";
        while (!(cin >> ispec) || ispec < 0 || ispec > 4) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << " Помилка! Введіть число від 0 до 4: ";
        }
        p[i].spec = static_cast<Specialnist>(ispec);

        cout << " оцінка з фізики (2..5): ";
        while (!(cin >> p[i].fizyka) || p[i].fizyka < 2 || p[i].fizyka > 5) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << " Помилка! Введіть оцінку (2..5): ";
        }

        cout << " оцінка з математики (2..5): ";
        while (!(cin >> p[i].matematika) || p[i].matematika < 2 || p[i].matematika > 5) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << " Помилка! Введіть оцінку (2..5): ";
        }

        cout << " оцінка з інформатики (2..5): ";
        while (!(cin >> p[i].informatyka) || p[i].informatyka < 2 || p[i].informatyka > 5) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << " Помилка! Введіть оцінку (2..5): ";
        }

        cin.ignore(10000, '\n');
        cout << "\n";
    }
}

// Вивід масиву у вигляді таблиці з 7 клітинками (Рівень А)
void Print(const Student* p, const int N) {
    // Оголошення змінних на початку функції
    int i;

    cout << "Список студентів групи (Рівень А):\n";
    cout << "=================================================================\n";
    cout << "|  №  | Прізвище      | Курс | Спец. | Фіз. | Мат. | Інформ. |\n";
    cout << "-----------------------------------------------------------------\n";

    for (i = 0; i < N; i++) {
        cout << "| " << setw(3) << right << i + 1 << " "
            << "| " << setw(13) << left << p[i].prizv << " "
            << "| " << setw(4) << right << p[i].kurs << " "
            << "| " << setw(5) << left << SpecToStr(p[i].spec) << " "
            << "| " << setw(4) << right << p[i].fizyka << " "
            << "| " << setw(4) << right << p[i].matematika << " "
            << "| " << setw(7) << right << p[i].informatyka << " |\n";
    }

    cout << "=================================================================\n\n";
}

// 1. Обчислення кількості студентів без трійок (оцінки 4 і 5)
int CountWithoutThrees(const Student* p, const int N) {
    // Оголошення змінних на початку функції
    int i;
    int count;

    count = 0;
    for (i = 0; i < N; i++) {
        if (p[i].fizyka >= 4 && p[i].matematika >= 4 && p[i].informatyka >= 4) {
            count++;
        }
    }
    return count;
}

// 2. Обчислення проценту студентів із середнім балом менше 4
double PercentAvgLessThan4(const Student* p, const int N) {
    // Оголошення змінних на початку функції
    int i;
    int count;
    double avg;

    if (N <= 0) {
        return 0.0;
    }

    count = 0;
    for (i = 0; i < N; i++) {
        avg = (p[i].fizyka + p[i].matematika + p[i].informatyka) / 3.0;
        if (avg < 4.0) {
            count++;
        }
    }
    return (100.0 * count) / N;
}