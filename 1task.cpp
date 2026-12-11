#include <iostream>
#include <string>
#include <cassert>
#include <stdexcept>


//Класс Fraction: обыкновенная дробь с автоматическим сокращением
class Fraction {
private:
    int numerator;   //Числитель
    int denominator; //Знаменатель

    //Алгоритм Евклида: наибольший общий делитель
    static int gcd(int a, int b) {
        a = a < 0 ? -a : a;
        b = b < 0 ? -b : b;
        while (b != 0) {
            int remainder = b;
            b = a % b;
            a = remainder;
        }
        return a;
    }

    //Приведение к каноническому виду
    void normalize() {
        if (denominator == 0) {
            throw std::invalid_argument("Знаменатель не может быть нуля");
        }
        if (denominator < 0) {
            numerator   = -numerator;
            denominator = -denominator;
        }
        int common_divisor = gcd(numerator, denominator);
        if (common_divisor != 0) {
            numerator   /= common_divisor;
            denominator /= common_divisor;
        }
    }

public:
    //Конструкторы
    Fraction(int n = 0, int d = 1) : numerator(n), denominator(d) {
        normalize();
    }

    //Утилиты
    std::string dump() const {
        return std::to_string(numerator) + "/" + std::to_string(denominator);
    }

    //Оператор вывода в поток
    friend std::ostream& operator<<(std::ostream& os, const Fraction& f) {
        return os << f.numerator << "/" << f.denominator;
    }

    //Операторы сравнения. Сравнение a/b и c/d без приведения к общему знаменателю
    bool operator==(const Fraction& rhs) const {
        return numerator == rhs.numerator && denominator == rhs.denominator;
    }

    bool operator!=(const Fraction& rhs) const {
        return !(*this == rhs);
    }

    bool operator<(const Fraction& rhs) const {
        return numerator * rhs.denominator < rhs.numerator * denominator;
    }

    bool operator>(const Fraction& rhs) const {
        return rhs < *this;
    }

    bool operator<=(const Fraction& rhs) const {
        return !(rhs < *this);
    }

    bool operator>=(const Fraction& rhs) const {
        return !(*this < rhs);
    }

    //Арифметические операторы
    Fraction operator+(const Fraction& rhs) const {
        return Fraction(
            numerator * rhs.denominator + rhs.numerator * denominator,
            denominator * rhs.denominator
        );
    }

    Fraction operator-(const Fraction& rhs) const {
        return Fraction(
            numerator * rhs.denominator - rhs.numerator * denominator,
            denominator * rhs.denominator
        );
    }

    Fraction operator*(const Fraction& rhs) const {
        return Fraction(numerator * rhs.numerator, denominator * rhs.denominator);
    }

    Fraction operator/(const Fraction& rhs) const {
        return Fraction(numerator * rhs.denominator, denominator * rhs.numerator);
    }

    //Унарный минус
    Fraction operator-() const {
        return Fraction(-numerator, denominator);
    }

    //Операторы инкремента/декремента. Увеличивает на 1, возвращает ссылку
    Fraction& operator++() {
        numerator += denominator;
        return *this;
    }

    //Увеличивает на 1, возвращает копию старого значения
    Fraction operator++(int) {
        Fraction old = *this;
        numerator += denominator;
        return old;
    }

    //Уменьшает на 1, возвращает ссылку
    Fraction& operator--() {
        numerator -= denominator;
        return *this;
    }

    //Уменьшает на 1, возвращает копию старого значения
    Fraction operator--(int) {
        Fraction old = *this;
        numerator -= denominator;
        return old;
    }
};

//Юнит-тесты
int main() {
    //Тест 1: Конструкторы и dump
    {
        Fraction f1(3, 4);
        Fraction f2(4, 5);
        assert(f1.dump() == "3/4");
        assert(f2.dump() == "4/5");
    }

    //Тест 2: Неравенство
    {
        Fraction f1(4, 3);
        Fraction f2(6, 11);
        assert(!(f1 == f2));
        assert(f1 != f2);
        assert(!(f1 < f2));
        assert(f1 > f2);
        assert(!(f1 <= f2));
        assert(f1 >= f2);
    }

    //Тест 3: Равенство (после сокращения)
    {
        Fraction f1(4, 3);
        Fraction f2(8, 6);
        assert(f1 == f2);
        assert(!(f1 != f2));
        assert(!(f1 < f2));
        assert(!(f1 > f2));
        assert(f1 <= f2);
        assert(f1 >= f2);
    }

    //Тест 4: Арифметика и инкремент/декремент
    {
        Fraction f1(3, 4);
        Fraction f2(4, 5);
        assert((f1 + f2).dump() == "31/20");
        assert((f1 - f2).dump() == "-1/20");
        assert((f1 * f2).dump() == "3/5");
        assert((f1 / f2).dump() == "15/16");
        assert((++f1 * f2).dump() == "7/5");
        assert(f1.dump() == "7/4");
        assert((f1-- * f2).dump() == "7/5");
        assert(f1.dump() == "3/4");
    }

    //Тест 5: Унарный минус
    {
        Fraction f1(2, 3);
        Fraction f2(-2, 3);
        assert((-f1).dump() == "-2/3");
        assert((-f2).dump() == "2/3");
        assert((-f1) == f2);
    }

    //Тест 6: Сокращение дробей
    {
        Fraction f1(4, 8);
        Fraction f2(2, 4);
        Fraction f3(1, 2);
        assert(f1.dump() == "1/2");
        assert(f2.dump() == "1/2");
        assert(f3.dump() == "1/2");
        assert(f1 == f2);
        assert(f2 == f3);
    }

    //Тест 7: Отрицательные дроби и отрицательный знаменатель
    {
        Fraction f1(-3, 4);
        Fraction f2(3, -4);
        Fraction f3(-3, -4);
        assert(f1.dump() == "-3/4");
        assert(f2.dump() == "-3/4");
        assert(f3.dump() == "3/4");
        assert(f1 == f2);
        assert(f1 != f3);
    }

    std::cout << "Тесты пройдены!" << std::endl;
    return 0;
}