#include "BaseModel.hpp"
#include "SpamExceptions.hpp"
#include <iostream>

int BaseModel::noviyId()
{
    ++s_schetchik;
    return s_schetchik;
}

int BaseModel::vsegoModeley()
{
    return s_schetchik;
}

BaseModel::BaseModel()
    : m_id(noviyId()), m_imya("Без названия"), m_nabor(nullptr),
      m_strategiya(std::make_unique<ObychniyPorog>()),
      m_lyambdaPravilo([](double p) { return p >= 0.5; })
{
}

BaseModel::BaseModel(const std::string& imya, std::shared_ptr<NaborSMS> nabor)
    : m_id(noviyId()), m_imya(imya), m_nabor(std::move(nabor)),
      m_strategiya(std::make_unique<ObychniyPorog>()),
      m_lyambdaPravilo([](double p) { return p >= 0.5; })
{
}

BaseModel::BaseModel(const BaseModel& other)
    : m_id(noviyId()), m_imya(other.m_imya + "_copy"),
      m_strategiya(std::make_unique<ObychniyPorog>()),
      m_lyambdaPravilo(other.m_lyambdaPravilo)
{
    if (other.m_nabor != nullptr)
    {
        m_nabor = std::make_shared<NaborSMS>(*other.m_nabor);
    }
}

BaseModel& BaseModel::operator=(const BaseModel& other)
{
    if (this == &other)
    {
        return *this;
    }

    m_imya = other.m_imya;
    if (other.m_nabor != nullptr)
    {
        m_nabor = std::make_shared<NaborSMS>(*other.m_nabor);
    }
    else
    {
        m_nabor = nullptr;
    }
    m_strategiya = std::make_unique<ObychniyPorog>();
    m_lyambdaPravilo = other.m_lyambdaPravilo;
    return *this;
}

BaseModel::~BaseModel() noexcept
{
}

std::string BaseModel::zagolovok() const
{
    std::string nazvanieNabora = (m_nabor != nullptr) ? m_nabor->getNazvanie() : "нет набора";
    return "Модель #" + std::to_string(m_id) + " [" + m_imya + "] (набор: " + nazvanieNabora + ")";
}

std::shared_ptr<NaborSMS> BaseModel::getNabor() const
{
    return m_nabor;
}

std::string BaseModel::opisanie() const
{
    std::string rezhim = (m_strategiya != nullptr) ? m_strategiya->nazvanieRezhima() : "не задан";
    return zagolovok() + ", режим: " + rezhim;
}

std::string BaseModel::kategoriya() const
{
    return "Базовая модель обнаружения спама";
}

void BaseModel::setStrategiya(std::unique_ptr<IPorogStrategiya> novayaStrategiya)
{
    if (novayaStrategiya != nullptr)
    {
        m_strategiya = std::move(novayaStrategiya);
    }
}

bool BaseModel::proveritTekst(const std::string& tekst) const
{
    if (!gotovaKRabote())
    {
        throw ModelNeObuchena(m_imya);
    }
    double p = veroyatnostSpama(tekst);
    return m_strategiya->etoSpam(p);
}

void BaseModel::setLyambdaPravilo(std::function<bool(double)> pravilo)
{
    m_lyambdaPravilo = std::move(pravilo);
}

bool BaseModel::proveritCherezLyambdu(const std::string& tekst) const
{
    if (!gotovaKRabote())
    {
        throw ModelNeObuchena(m_imya);
    }
    if (!m_lyambdaPravilo)
    {
        throw std::bad_function_call();
    }
    double p = veroyatnostSpama(tekst);
    return m_lyambdaPravilo(p);
}

void BaseModel::pereimenovatNabor(const std::string& novoeNazvanie)
{
    if (m_nabor != nullptr)
    {
        m_nabor->setNazvanie(novoeNazvanie);
    }
}

std::string BaseModel::getImya() const { return m_imya; }
int BaseModel::getId() const { return m_id; }

std::ostream& operator<<(std::ostream& out, const BaseModel& model)
{
    out << model.opisanie();
    return out;
}
