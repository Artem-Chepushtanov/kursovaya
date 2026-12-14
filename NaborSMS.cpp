#include "NaborSMS.hpp"
#include "SpamExceptions.hpp"
#include <iostream>

// Конструктор по умолчанию
NaborSMS::NaborSMS()
    : m_nazvanie("Основной набор"), m_slovarGotov(false)
{
    std::cout << "[NaborSMS] Создан набор \"" << m_nazvanie << "\"\n";
}

// Конструктор с названием
NaborSMS::NaborSMS(const std::string& nazvanie)
    : m_nazvanie(nazvanie), m_slovarGotov(false)
{
    std::cout << "[NaborSMS] Создан набор \"" << m_nazvanie << "\"\n";
}

// Конструктор копирования
NaborSMS::NaborSMS(const NaborSMS& other)
    : m_nazvanie(other.m_nazvanie + " (копия)"), m_elementy(other.m_elementy), m_slovarGotov(other.m_slovarGotov)
{
    std::cout << "[NaborSMS] Скопирован набор \"" << m_nazvanie << "\"\n";
}

// Деструктор (помечен noexcept по требованиям ЛР 5)
NaborSMS::~NaborSMS() noexcept
{
    std::cout << "[NaborSMS] Уничтожен набор \"" << m_nazvanie << "\" (в нём было " << m_elementy.size() << " SMS)\n";
}

// Подготовить словарь признаков (выбрасывает исключение, если набор пустой)
void NaborSMS::obuchit()
{
    if (m_elementy.empty())
    {
        throw OshibkaObucheniya("набор \"" + m_nazvanie + "\" пустой");
    }
    m_slovarGotov = true;
    std::cout << "[NaborSMS] Словарь признаков набора \"" << m_nazvanie << "\" подготовлен (" << m_elementy.size() << " SMS)\n";
}

// Сбросить готовность словаря
void NaborSMS::sbrositObuchenie()
{
    m_slovarGotov = false;
    std::cout << "[NaborSMS] Словарь набора \"" << m_nazvanie << "\" сброшен\n";
}

// Проверка готовности
bool NaborSMS::obuchena() const
{
    return m_slovarGotov;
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
