#pragma once
#include "BaseModel.hpp"
#include "IObuchaemaya.hpp"
#include <string>
#include <memory>

// Множественное наследование: абстрактный класс BaseModel + интерфейс IObuchaemaya
class NaiveBayesModel : public BaseModel, public IObuchaemaya
{
private:
    double m_sglazhivanie;
    bool m_obuchena;

public:
    NaiveBayesModel();
    NaiveBayesModel(const std::string& imya, std::shared_ptr<NaborSMS> nabor, double sglazhivanie);
    NaiveBayesModel(const NaiveBayesModel& other);
    NaiveBayesModel(NaiveBayesModel&& other) noexcept;
    NaiveBayesModel& operator=(const NaiveBayesModel& other);
    NaiveBayesModel& operator=(NaiveBayesModel&& other) noexcept = default;
    ~NaiveBayesModel() noexcept override;

    // Реализация интерфейса IObuchaemaya
    void obuchit() override;
    void sbrositObuchenie() override;
    bool obuchena() const override;

    // Реализация чисто виртуальных методов BaseModel
    double veroyatnostSpama(const std::string& tekst) const override;
    bool gotovaKRabote() const override;
    std::unique_ptr<BaseModel> Clone() const override;

    // Позднее связывание (переопределение виртуального метода)
    std::string opisanie() const override;

    // Раннее связывание (скрытие невиртуального метода базы)
    std::string kategoriya() const;

    void otpravitVZhurnal() const;
};
