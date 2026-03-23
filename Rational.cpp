/*
 * Кто выполнил: Шилов Никита Дмитриевич, КБ-251
 * Что делает: методы класса Rational
 * Вход: числитель и знаменатель через пробел
 * Выход: результаты операций над дробями
 */

#include "Rational.h"
#include <numeric>
#include <iostream>

using namespace std;

// сокращаем дробь, знаменатель делаем положительным
void Rational::normalize() {
    if (den < 0) {
        num = -num;
        den = -den;
    }
    int g = gcd(abs(num), den);
    num /= g;
    den /= g;
}

Rational::Rational(int numerator, int denominator) : num(numerator), den(denominator) {
    if (den == 0) {
        cerr << "Ошибка: знаменатель равен нулю\n";
        den = 1;
    }
    normalize();
}

int Rational::Numerator() const   { return num; }
int Rational::Denominator() const { return den; }

// унарный плюс
Rational Rational::operator+() const { return *this; }

// унарный минус
Rational Rational::operator-() const { return Rational(-num, den); }

// сложение дробей
Rational Rational::operator+(const Rational& other) const {
    return Rational(num * other.den + other.num * den, den * other.den);
}

// вычитание дробей
Rational Rational::operator-(const Rational& other) const {
    return Rational(num * other.den - other.num * den, den * other.den);
}

// умножение дробей
Rational Rational::operator*(const Rational& other) const {
    return Rational(num * other.num, den * other.den);
}

// деление дробей
Rational Rational::operator/(const Rational& other) const {
    if (other.num == 0) {
        cerr << "Ошибка: деление на ноль\n";
        return Rational(0, 1);
    }
    return Rational(num * other.den, den * other.num);
}

// операции с целым числом
Rational Rational::operator+(int n) const { return *this + Rational(n); }
Rational Rational::operator-(int n) const { return *this - Rational(n); }
Rational Rational::operator*(int n) const { return *this * Rational(n); }
Rational Rational::operator/(int n) const { return *this / Rational(n); }

// составные операторы
Rational& Rational::operator+=(const Rational& other) { *this = *this + other; return *this; }
Rational& Rational::operator-=(const Rational& other) { *this = *this - other; return *this; }
Rational& Rational::operator*=(const Rational& other) { *this = *this * other; return *this; }
Rational& Rational::operator/=(const Rational& other) { *this = *this / other; return *this; }

// равенство: a/b == c/d если a*d == b*c
bool Rational::operator==(const Rational& other) const {
    return num * other.den == other.num * den;
}

bool Rational::operator!=(const Rational& other) const {
    return !(*this == other);
}

// вывод в виде числитель/знаменатель
ostream& operator<<(ostream& out, const Rational& r) {
    out << r.num << "/" << r.den;
    return out;
}

// ввод двух чисел: числитель знаменатель
istream& operator>>(istream& in, Rational& r) {
    int n, d;
    in >> n >> d;
    if (d == 0) {
        cerr << "Ошибка: знаменатель равен нулю\n";
        d = 1;
    }
    r = Rational(n, d);
    return in;
}
