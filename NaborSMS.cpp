#include "NaborSMS.hpp"
#include "SpamExceptions.hpp"
#include <iostream>

NaborSMS::NaborSMS()
    : m_nazvanie("Основной набор"), m_slovarGotov(false)
{
    std::cout << "[NaborSMS] Создан набор \"" << m_nazvanie << "\"\n";
}

NaborSMS::NaborSMS(const std::string& nazvanie)
    : m_nazvanie(nazvanie), m_slovarGotov(false)
{
    std::cout << "[NaborSMS] Создан набор \"" << m_nazvanie << "\"\n";
}

NaborSMS::NaborSMS(const NaborSMS& other)
    : m_nazvanie(other.m_nazvanie + " (копия)"), m_elementy(other.m_elementy), m_slovarGotov(other.m_slovarGotov)
{
    std::cout << "[NaborSMS] Скопирован набор \"" << m_nazvanie << "\"\n";
}

NaborSMS::~NaborSMS() noexcept
{
    std::cout << "[NaborSMS] Уничтожен набор \"" << m_nazvanie << "\" (в нём было " << m_elementy.size() << " SMS)\n";
}

void NaborSMS::obuchit()
{
    if (m_elementy.empty())
    {
        throw OshibkaObucheniya("набор \"" + m_nazvanie + "\" пустой");
    }
    m_slovarGotov = true;
    std::cout << "[NaborSMS] Словарь признаков набора \"" << m_nazvanie << "\" подготовлен (" << m_elementy.size() << " SMS)\n";
}

void NaborSMS::sbrositObuchenie()
{
    m_slovarGotov = false;
    std::cout << "[NaborSMS] Словарь набора \"" << m_nazvanie << "\" сброшен\n";
}

bool NaborSMS::obuchena() const
{
    return m_slovarGotov;
}

// Первая версия перегрузки: поиск по номеру отправителя
const SMS* NaborSMS::naytiSMS(const std::string& otpravitel) const
{
    for (const auto& sms : m_elementy)
    {
        if (sms.getotpravitel() == otpravitel)
        {
            return &sms;
        }
    }
    return nullptr;
}

// Вторая версия перегрузки: поиск по порядковому индексу
const SMS* NaborSMS::naytiSMS(std::size_t indeks) const
{
    if (indeks < m_elementy.size())
    {
        return &m_elementy[indeks];
    }
    return nullptr;
}

void NaborSMS::dobavitSMS(const std::string& tekst, const std::string& otpravitel, bool etoSpam)
{
    m_elementy.emplace_back(tekst, otpravitel, etoSpam);
}

void NaborSMS::setNazvanie(const std::string& nazvanie)
{
    m_nazvanie = nazvanie;
}

std::string NaborSMS::getNazvanie() const
{
    return m_nazvanie;
}

void NaborSMS::pechat() const
{
    std::cout << "Набор \"" << m_nazvanie << "\" (" << m_elementy.size() << " шт.):\n";
    for (const auto& sms : m_elementy)
    {
        std::cout << sms << "\n";
    }
}

std::size_t NaborSMS::razmer() const
{
    return m_elementy.size();
}

const std::vector<SMS>& NaborSMS::getElementy() const
{
    return m_elementy;
}

