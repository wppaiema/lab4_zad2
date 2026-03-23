#include <iostream>

using namespace std;

// класс рационального числа (дробь)
class Rational {
private:
    int num; // числитель
    int den; // знаменатель, всегда > 0

    void normalize(); // сокращение дроби

public:
    Rational(int numerator = 0, int denominator = 1);

    int Numerator() const;
    int Denominator() const;

    // унарные
    Rational operator+() const;
    Rational operator-() const;

    // арифметика с дробью
    Rational operator+(const Rational& other) const;
    Rational operator-(const Rational& other) const;
    Rational operator*(const Rational& other) const;
    Rational operator/(const Rational& other) const;

    // арифметика с int
    Rational operator+(int n) const;
    Rational operator-(int n) const;
    Rational operator*(int n) const;
    Rational operator/(int n) const;

    // составные
    Rational& operator+=(const Rational& other);
    Rational& operator-=(const Rational& other);
    Rational& operator*=(const Rational& other);
    Rational& operator/=(const Rational& other);

    // сравнение
    bool operator==(const Rational& other) const;
    bool operator!=(const Rational& other) const;

    // ввод/вывод
    friend ostream& operator<<(ostream& out, const Rational& r);
    friend istream& operator>>(istream& in, Rational& r);
};
