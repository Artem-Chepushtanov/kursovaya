#include "NaiveBayesModel.hpp"
#include <iostream>

// Вспомогательная функция, принимающая объект по базовой ссылке (для демонстрации *this)
static void pechatVZhurnale(const BaseModel& model)
{
    std::cout << "[Журнал моделей] Зарегистрирована: " << model.opisanie() << "\n";
}

// Конструктор по умолчанию
NaiveBayesModel::NaiveBayesModel()
    : BaseModel(), m_sglazhivanie(1.0)
{
    std::cout << "[NaiveBayesModel] Конструктор по умолчанию\n";
}

// Конструктор с параметрами (вызов конструктора базы в списке инициализации)
NaiveBayesModel::NaiveBayesModel(const std::string& imya, std::shared_ptr<NaborSMS> nabor, double sglazhivanie)
    : BaseModel(imya, std::move(nabor)), m_sglazhivanie(sglazhivanie)
{
    std::cout << "[NaiveBayesModel] Создан классификатор (сглаживание=" << m_sglazhivanie << ")\n";
}

// Конструктор копирования (вызывает глубокий конструктор копирования базы)
NaiveBayesModel::NaiveBayesModel(const NaiveBayesModel& other)
    : BaseModel(other), m_sglazhivanie(other.m_sglazhivanie)
{
    std::cout << "[NaiveBayesModel] Скопирован классификатор\n";
}

// Конструктор перемещения
NaiveBayesModel::NaiveBayesModel(NaiveBayesModel&& other) noexcept
    : BaseModel(std::move(other)), m_sglazhivanie(other.m_sglazhivanie)
{
    std::cout << "[NaiveBayesModel] Перемещён классификатор\n";
}

// Оператор присваивания с проверкой самоприсваивания (this)
NaiveBayesModel& NaiveBayesModel::operator=(const NaiveBayesModel& other)
{
    if (this == &other)
    {
        return *this;
    }
    BaseModel::operator=(other);
    m_sglazhivanie = other.m_sglazhivanie;
    return *this;
}

// Деструктор
NaiveBayesModel::~NaiveBayesModel()
{
    std::cout << "[NaiveBayesModel] Уничтожен классификатор \"" << getImya() << "\"\n";
}

// Расчёт вероятности спама (простая проверка наличия ключевых слов)
double NaiveBayesModel::veroyatnostSpama(const std::string& tekst) const
{
    if (tekst.find("Выиграйте") != std::string::npos || tekst.find("Скидка") != std::string::npos)
    {
        return 0.92;
    }
    return 0.15;
}

// Виртуальное клонирование (глубокая копия)
std::unique_ptr<BaseModel> NaiveBayesModel::Clone() const
{
    return std::make_unique<NaiveBayesModel>(*this);
}

// Переопределение с вызовом BaseModel::opisanie()
std::string NaiveBayesModel::opisanie() const
{
    return BaseModel::opisanie() + " | тип: NaiveBayes (сглаживание: " + std::to_string(m_sglazhivanie) + ")";
}

// Передача текущего объекта (*this) внешней функции
void NaiveBayesModel::otpravitVZhurnal() const
{
    pechatVZhurnale(*this);
}
