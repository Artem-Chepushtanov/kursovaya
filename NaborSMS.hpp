#pragma once
#include "SMS.hpp"
#include "IObuchaemaya.hpp"
#include <vector>
#include <string>
#include <cstddef>

// Набор SMS (реализует интерфейс IObuchaemaya и захват [this] в алгоритмах)
class NaborSMS : public IObuchaemaya
{
public:
    NaborSMS();
    NaborSMS(const std::string& nazvanie);
    NaborSMS(const NaborSMS& other);
    ~NaborSMS() noexcept override;

    void obuchit() override;
    void sbrositObuchenie() override;
    bool obuchena() const override;

    // Перегрузка методов поиска SMS (из ЛР 6)
    const SMS* naytiSMS(const std::string& otpravitel) const;
    const SMS* naytiSMS(std::size_t indeks) const;

    // Метод с использованием алгоритма и захвата [this] в лямбде
    std::size_t poschitatKorotkiySpam() const;
    void setMinDlinaSpama(std::size_t dlina);

    void dobavitSMS(const std::string& tekst, const std::string& otpravitel, bool etoSpam);
    void setNazvanie(const std::string& nazvanie);
    std::string getNazvanie() const;
    void pechat() const;
    std::size_t razmer() const;
    const std::vector<SMS>& getElementy() const;

private:
    std::string m_nazvanie;
    std::vector<SMS> m_elementy;
    bool m_slovarGotov;
    std::size_t m_minDlinaSpama;
};
