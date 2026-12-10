#pragma once
#include "BaseModel.hpp"
#include <string>
#include <memory>

// Второй наследник: модель на основе правил (final запрещает дальнейшее наследование)
class RuleModel final : public BaseModel
{
private:
    std::string m_stopSlovo; // ключевое слово для блокировки

public:
    RuleModel(const std::string& imya, std::shared_ptr<NaborSMS> nabor, const std::string& stopSlovo);
    ~RuleModel() override;

    // Реализация чисто виртуальных методов
    double veroyatnostSpama(const std::string& tekst) const override;
    std::unique_ptr<BaseModel> Clone() const override;

    // Переопределение БЕЗ вызова BaseModel::opisanie()
    std::string opisanie() const override;
};
