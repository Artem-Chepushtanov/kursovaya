#pragma once
#include "BaseModel.hpp"
#include <string>
#include <memory>

// Первый наследник: наивный байесовский классификатор
class NaiveBayesModel : public BaseModel
{
private:
    double m_sglazhivanie; // коэффициент сглаживания Лапласа

public:
    // Конструкторы и деструктор
    NaiveBayesModel();
    NaiveBayesModel(const std::string& imya, std::shared_ptr<NaborSMS> nabor, double sglazhivanie);
    NaiveBayesModel(const NaiveBayesModel& other);
    NaiveBayesModel(NaiveBayesModel&& other) noexcept;
    NaiveBayesModel& operator=(const NaiveBayesModel& other);
    NaiveBayesModel& operator=(NaiveBayesModel&& other) noexcept = default;
    ~NaiveBayesModel() override;

    // Реализация чисто виртуальных методов
    double veroyatnostSpama(const std::string& tekst) const override;
    std::unique_ptr<BaseModel> Clone() const override;

    // Переопределение с вызовом метода базового класса
    std::string opisanie() const override;

    // Демонстрация передачи текущего объекта (*this)
    void otpravitVZhurnal() const;
};
