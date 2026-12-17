#include "NaiveBayesModel.hpp"
#include "SpamExceptions.hpp"
#include <iostream>

static void pechatVZhurnale(const BaseModel& model)
{
    std::cout << "[Журнал моделей] Зарегистрирована: " << model.opisanie() << "\n";
}

NaiveBayesModel::NaiveBayesModel()
    : BaseModel(), m_sglazhivanie(1.0), m_obuchena(false)
{
    std::cout << "[NaiveBayesModel] Конструктор по умолчанию\n";
}

NaiveBayesModel::NaiveBayesModel(const std::string& imya, std::shared_ptr<NaborSMS> nabor, double sglazhivanie)
    : BaseModel(imya, std::move(nabor)), m_sglazhivanie(sglazhivanie), m_obuchena(false)
{
    std::cout << "[NaiveBayesModel] Создан классификатор (сглаживание=" << m_sglazhivanie << ")\n";
}

NaiveBayesModel::NaiveBayesModel(const NaiveBayesModel& other)
    : BaseModel(other), m_sglazhivanie(other.m_sglazhivanie), m_obuchena(other.m_obuchena)
{
    std::cout << "[NaiveBayesModel] Скопирован классификатор\n";
}

NaiveBayesModel::NaiveBayesModel(NaiveBayesModel&& other) noexcept
    : BaseModel(std::move(other)), m_sglazhivanie(other.m_sglazhivanie), m_obuchena(other.m_obuchena)
{
    std::cout << "[NaiveBayesModel] Перемещён классификатор\n";
}

NaiveBayesModel& NaiveBayesModel::operator=(const NaiveBayesModel& other)
{
    if (this == &other)
    {
        return *this;
    }
    BaseModel::operator=(other);
    m_sglazhivanie = other.m_sglazhivanie;
    m_obuchena = other.m_obuchena;
    return *this;
}

NaiveBayesModel::~NaiveBayesModel() noexcept
{
    std::cout << "[NaiveBayesModel] Уничтожен классификатор \"" << getImya() << "\"\n";
}

// Обучение (выбрасывает исключение OshibkaObucheniya, если набор пустой)
void NaiveBayesModel::obuchit()
{
    auto nabor = getNabor();
    if (nabor == nullptr || nabor->razmer() == 0)
    {
        throw OshibkaObucheniya("нельзя обучить модель \"" + getImya() + "\" на пустом наборе");
    }
    m_obuchena = true;
    std::cout << "[NaiveBayesModel] \"" << getImya() << "\" обучена на " << nabor->razmer() << " SMS\n";
}

void NaiveBayesModel::sbrositObuchenie()
{
    m_obuchena = false;
    std::cout << "[NaiveBayesModel] Обучение модели \"" << getImya() << "\" сброшено\n";
}

bool NaiveBayesModel::obuchena() const
{
    return m_obuchena;
}

double NaiveBayesModel::veroyatnostSpama(const std::string& tekst) const
{
    if (tekst.find("Выиграйте") != std::string::npos)
    {
        return 0.95;
    }
    if (tekst.find("Акция") != std::string::npos)
    {
        return 0.70;
    }
    return 0.15;
}

bool NaiveBayesModel::gotovaKRabote() const
{
    return m_obuchena;
}

std::unique_ptr<BaseModel> NaiveBayesModel::Clone() const
{
    return std::make_unique<NaiveBayesModel>(*this);
}

std::string NaiveBayesModel::opisanie() const
{
    std::string status = m_obuchena ? "обучена" : "не обучена";
    return BaseModel::opisanie() + " | статус: " + status + " | тип: NaiveBayes";
}

// Невиртуальный метод (раннее связывание)
std::string NaiveBayesModel::kategoriya() const
{
    return "Вероятностный классификатор (NaiveBayes)";
}

void NaiveBayesModel::otpravitVZhurnal() const
{
    pechatVZhurnale(*this);
}
