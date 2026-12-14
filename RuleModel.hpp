#pragma once
#include "BaseModel.hpp"
#include <string>
#include <memory>

// Второй наследник: фильтр правил (интерфейс IObuchaemaya НЕ реализует)
class RuleModel final : public BaseModel
{
private:
    std::string m_stopSlovo;

public:
    RuleModel(const std::string& imya, std::shared_ptr<NaborSMS> nabor, const std::string& stopSlovo);
    ~RuleModel() noexcept override;

    double veroyatnostSpama(const std::string& tekst) const override;
    bool gotovaKRabote() const override;
    std::unique_ptr<BaseModel> Clone() const override;
    std::string opisanie() const override;
};
