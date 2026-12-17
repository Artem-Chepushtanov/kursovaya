#pragma once
#include <iostream>
#include <iomanip>
#include <compare>

// Значимый класс: оценка риска спама в баллах (хранит целое число сотых долей балла)
class OcenkaSpama
{
private:
    long long m_sotye;

public:
    OcenkaSpama() = default;

    explicit OcenkaSpama(long long bally, int sotye = 0)
        : m_sotye(bally * 100 + sotye)
    {}

    // Составной арифметический оператор += (метод класса)
    OcenkaSpama& operator+=(OcenkaSpama other)
    {
        m_sotye += other.m_sotye;
        return *this;
    }

    // Бинарный оператор + (свободная дружественная функция, выражена через +=)
    friend OcenkaSpama operator+(OcenkaSpama left, OcenkaSpama right)
    {
        left += right;
        return left;
    }

    // Умножение оценки на коэффициент (справа и слева)
    friend OcenkaSpama operator*(OcenkaSpama ocenka, int mnozhitel)
    {
        ocenka.m_sotye *= mnozhitel;
        return ocenka;
    }

    friend OcenkaSpama operator*(int mnozhitel, OcenkaSpama ocenka)
    {
        return ocenka * mnozhitel;
    }

    // Все шесть операторов сравнения (==, !=, <, <=, >, >=) по стандарту C++20
    auto operator<=>(const OcenkaSpama&) const = default;

    // Дружественная функция вывода в поток (нужен доступ к закрытому полю m_sotye)
    friend std::ostream& operator<<(std::ostream& out, OcenkaSpama ocenka)
    {
        out << (ocenka.m_sotye / 100) << ","
            << std::setw(2) << std::setfill('0') << (ocenka.m_sotye % 100)
            << std::setfill(' ') << " б.";
        return out;
    }
};
