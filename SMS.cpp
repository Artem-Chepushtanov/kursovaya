#include "SMS.hpp"
#include <iostream>

SMS::SMS(const std::string& tekst, const std::string& otpravitel, bool etospam)
    : m_tekst(tekst), m_otpravitel(otpravitel), m_etospam(etospam), m_estmetka(true)
{
    std::cout << "[SMS] Создано сообщение от " << m_otpravitel << "\n";
}

SMS::SMS()
    : m_tekst(""), m_otpravitel(""), m_etospam(false), m_estmetka(false)
{
    std::cout << "[SMS] Создано пустое сообщение\n";
}

SMS::~SMS() noexcept
{
    std::cout << "[SMS] Уничтожено сообщение от " << m_otpravitel << "\n";
}

void SMS::pomititkakspam()
{
    m_etospam = true;
    m_estmetka = true;
}

void SMS::pomititkaknespam()
{
    m_etospam = false;
    m_estmetka = true;
}

void SMS::pechat() const
{
    std::cout << *this << "\n";
}

std::string SMS::gettekst() const { return m_tekst; }
std::string SMS::getotpravitel() const { return m_otpravitel; }
bool SMS::etospam() const { return m_etospam; }
bool SMS::estmetka() const { return m_estmetka; }

// Сравнение двух SMS по тексту и отправителю
bool SMS::operator==(const SMS& other) const
{
    return m_tekst == other.m_tekst && m_otpravitel == other.m_otpravitel;
}

// Дружественный оператор вывода в поток
std::ostream& operator<<(std::ostream& out, const SMS& sms)
{
    std::string status = "не размечено";
    if (sms.m_estmetka)
    {
        status = sms.m_etospam ? "спам" : "не спам";
    }
    out << "SMS от " << sms.m_otpravitel << ": \"" << sms.m_tekst << "\" | метка: " << status;
    return out;
}

