#pragma once
#include "SMS.hpp"
#include <vector>
#include <string>
#include <cstddef>

// Набор SMS (композиция: содержит SMS и владеет ими)
class NaborSMS
{
public:
    // Конструктор по умолчанию
    NaborSMS();
    // Конструктор с названием набора
    NaborSMS(const std::string& nazvanie);
    // Конструктор копирования (для наглядности при глубоком копировании)
    NaborSMS(const NaborSMS& other);
    // Деструктор
    ~NaborSMS();

    // Содержательные методы
    void dobavitSMS(const std::string& tekst, const std::string& otpravitel, bool etoSpam);
    void setNazvanie(const std::string& nazvanie);
    std::string getNazvanie() const;
    void pechat() const;
    std::size_t razmer() const;
    const std::vector<SMS>& getElementy() const;

private:
    std::string m_nazvanie;
    std::vector<SMS> m_elementy;
};
