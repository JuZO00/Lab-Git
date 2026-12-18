
#include <iostream>
#include <fstream>
#include <string>
using namespace std;
void viewresults()
{
    ifstream fin("test.txt");
    if (!fin.is_open()) {
        cout << "Файл з результатами не знайдено" << endl;
        return;
    }
    string line;
    while (getline(fin, line)) {
        cout << line << endl;
    }
    fin.close();
}
double calculateone(double x, int n)
{
    double P = 1;
    for (int j = 2; j <= n - 2; j++) {
        P *= j * j;
    }
    return P;
}
double calculatetwo(double x, int n)
{
    double S = 0;
    for (int i = 0; i <= n - 1; i++) {
        double A = 1;
        for (int j = 0; j <= n - 1; j++) {
            A = A * (x + i * i + j);
        }
        S += A;
    }
    return S;
}
double calculatey(double x, int n)
{
    if (x < 0) {
        return calculateone(x, n);
    }
    else {
        return calculatetwo(x, n);
    }
}
void calculations()
{
    double a, b, h;
    int n, save;
    cout << "Введiть початок iнтервалу a: ";
    cin >> a;
    cout << "Введiть кiнець iнтервалу b: ";
    cin >> b;
    cout << "Введiть крок h: ";
    cin >> h;
    cout << "Введiть n: ";
    cin >> n;
    if (a >= b || h <= 0 || n <= 0) {
        cout << "Некоректнi вхiднi данi!" << endl;
        return;
    }
    cout << "Записати результати у файл? (1 - так, 0 - нi): ";
    cin >> save;
    ofstream fout;
    if (save == 1) {
        fout.open("test.txt", ios::app);
        if (!fout.is_open()) {
            cout << "Помилка вiдкриття файлу!" << endl;
            return;
        }
        fout << "\nРезультати обчислень на промiжку [" << a << "; " << b << "] з кроком " << h << ":" << endl;
    }
    cout << "Результати обчислень:" << endl;
    for (double x = a; x <= b; x += h) {
        double y = calculatey(x, n);
        cout << "x = " << x << "\t y = " << y << endl;
        if (save == 1) {
            fout << "x = " << x << "\t y = " << y << endl;
        }
    }
    if (save == 1) {
        fout.close();
        cout << "Результати успiшно записано у файл test.txt" << endl;
    }
}
int main()
{
    setlocale(LC_ALL, "Ukrainian");
    int choice;
    do {
        cout << "\n1 - Виконати обчислення" << endl;
        cout << "2 - Переглянути збереженi результати" << endl;
        cout << "0 - Вихiд" << endl;
        cout << "Ваш вибiр: ";
        cin >> choice;
        if (choice == 1) {
            calculations();
        }
        else if (choice == 2) {
            viewresults();
        }
        else if (choice == 0) {
            cout << "Завершення програми." << endl;
        }
        else {
            cout << "Невiрний вибiр!" << endl;
        }
    } while (choice != 0);
    return 0;
}
