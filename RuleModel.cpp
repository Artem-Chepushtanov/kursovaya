#include "RuleModel.hpp"
#include <iostream>

RuleModel::RuleModel(const std::string& imya, std::shared_ptr<NaborSMS> nabor, const std::string& stopSlovo)
    : BaseModel(imya, std::move(nabor)), m_stopSlovo(stopSlovo)
{
    std::cout << "[RuleModel] Создан фильтр по стоп слову \"" << m_stopSlovo << "\"\n";
}

RuleModel::~RuleModel() noexcept
{
    std::cout << "[RuleModel] Уничтожен фильтр \"" << getImya() << "\"\n";
}

double RuleModel::veroyatnostSpama(const std::string& tekst) const
{
    if (tekst.find(m_stopSlovo) != std::string::npos)
    {
        return 1.0;
    }
    return 0.0;
}

bool RuleModel::gotovaKRabote() const
{
    return true;
}

std::unique_ptr<BaseModel> RuleModel::Clone() const
{
    return std::make_unique<RuleModel>(*this);
}

std::string RuleModel::opisanie() const
{
    return "Фильтр правил -> " + zagolovok() + " | стоп слово: \"" + m_stopSlovo + "\"";
}
