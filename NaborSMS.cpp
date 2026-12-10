#include "NaborSMS.hpp"
#include <iostream>

// Конструктор по умолчанию
NaborSMS::NaborSMS()
    : m_nazvanie("Основной набор")
{
    std::cout << "[NaborSMS] Создан набор \"" << m_nazvanie << "\"\n";
}

// Конструктор с названием
NaborSMS::NaborSMS(const std::string& nazvanie)
    : m_nazvanie(nazvanie)
{
    std::cout << "[NaborSMS] Создан набор \"" << m_nazvanie << "\"\n";
}

// Конструктор копирования
NaborSMS::NaborSMS(const NaborSMS& other)
    : m_nazvanie(other.m_nazvanie + " (копия)"), m_elementy(other.m_elementy)
{
    std::cout << "[NaborSMS] Скопирован набор \"" << m_nazvanie << "\"\n";
}

// Деструктор
NaborSMS::~NaborSMS()
{
    std::cout << "[NaborSMS] Уничтожен набор \"" << m_nazvanie << "\" (в нём было " << m_elementy.size() << " SMS)\n";
}

// Добавить SMS в набор
void NaborSMS::dobavitSMS(const std::string& tekst, const std::string& otpravitel, bool etoSpam)
{
    m_elementy.emplace_back(tekst, otpravitel, etoSpam);
}

// Изменить название набора
void NaborSMS::setNazvanie(const std::string& nazvanie)
{
    m_nazvanie = nazvanie;
}

// Получить название набора
std::string NaborSMS::getNazvanie() const
{
    return m_nazvanie;
}

// Вывести все SMS
void NaborSMS::pechat() const
{
    std::cout << "Набор \"" << m_nazvanie << "\" (" << m_elementy.size() << " шт.):\n";
    for (const auto& sms : m_elementy)
    {
        sms.pechat();
    }
}

// Сколько SMS в наборе
std::size_t NaborSMS::razmer() const
{
    return m_elementy.size();
}

// Получить все SMS
const std::vector<SMS>& NaborSMS::getElementy() const
{
    return m_elementy;
}
