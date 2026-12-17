#include "NaborSMS.hpp"
#include "SpamExceptions.hpp"
#include <iostream>
#include <algorithm>

NaborSMS::NaborSMS()
    : m_nazvanie("Основной набор"), m_slovarGotov(false), m_minDlinaSpama(25)
{
}

NaborSMS::NaborSMS(const std::string& nazvanie)
    : m_nazvanie(nazvanie), m_slovarGotov(false), m_minDlinaSpama(25)
{
}

NaborSMS::NaborSMS(const NaborSMS& other)
    : m_nazvanie(other.m_nazvanie + " (копия)"),
      m_elementy(other.m_elementy),
      m_slovarGotov(other.m_slovarGotov),
      m_minDlinaSpama(other.m_minDlinaSpama)
{
}

NaborSMS::~NaborSMS() noexcept
{
}

void NaborSMS::obuchit()
{
    if (m_elementy.empty())
    {
        throw OshibkaObucheniya("набор \"" + m_nazvanie + "\" пустой");
    }
    m_slovarGotov = true;
}

void NaborSMS::sbrositObuchenie()
{
    m_slovarGotov = false;
}

bool NaborSMS::obuchena() const
{
    return m_slovarGotov;
}

const SMS* NaborSMS::naytiSMS(const std::string& otpravitel) const
{
    auto it = std::ranges::find_if(m_elementy, [&otpravitel](const SMS& sms) {
        return sms.getotpravitel() == otpravitel;
    });
    if (it != m_elementy.end())
    {
        return &(*it);
    }
    return nullptr;
}

const SMS* NaborSMS::naytiSMS(std::size_t indeks) const
{
    if (indeks < m_elementy.size())
    {
        return &m_elementy[indeks];
    }
    return nullptr;
}

// Захват [this] в лямбде внутри метода класса
std::size_t NaborSMS::poschitatKorotkiySpam() const
{
    return static_cast<std::size_t>(std::ranges::count_if(m_elementy, [this](const SMS& sms) {
        return sms.etospam() && sms.gettekst().size() <= m_minDlinaSpama;
    }));
}

void NaborSMS::setMinDlinaSpama(std::size_t dlina)
{
    m_minDlinaSpama = dlina;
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
