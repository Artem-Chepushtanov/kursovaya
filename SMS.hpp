#pragma once
#include <string>
#include <iostream>

// Одно SMS сообщение: текст, отправитель, метка
class SMS
{
public:
    SMS(const std::string& tekst, const std::string& otpravitel, bool etospam);
    SMS();
    ~SMS() noexcept;

    void pomititkakspam();
    void pomititkaknespam();
    void pechat() const;

    std::string gettekst() const;
    std::string getotpravitel() const;
    bool etospam() const;
    bool estmetka() const;

    // Перегрузка оператора сравнения == (в C++20 != создаётся автоматически)
    bool operator==(const SMS& other) const;

    // Дружественная функция вывода в поток (имеет доступ к закрытым полям)
    friend std::ostream& operator<<(std::ostream& out, const SMS& sms);

private:
    std::string m_tekst;
    std::string m_otpravitel;
    bool m_etospam;
    bool m_estmetka;
};

