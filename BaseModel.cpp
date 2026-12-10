#include "BaseModel.hpp"
#include <iostream>

// Генерация следующего номера модели
int BaseModel::noviyId()
{
    ++s_schetchik;
    return s_schetchik;
}

// Сколько всего моделей создано
int BaseModel::vsegoModeley()
{
    return s_schetchik;
}

// Конструктор по умолчанию
BaseModel::BaseModel()
    : m_id(noviyId()), m_imya("Без названия"), m_obuchena(false), m_nabor(nullptr)
{
    std::cout << "[BaseModel] Конструктор по умолчанию, ID=" << m_id << "\n";
}

// Конструктор с параметрами
BaseModel::BaseModel(const std::string& imya, std::shared_ptr<NaborSMS> nabor)
    : m_id(noviyId()), m_imya(imya), m_obuchena(false), m_nabor(std::move(nabor))
{
    std::cout << "[BaseModel] Создана база \"" << m_imya << "\", ID=" << m_id << "\n";
}

// Конструктор копирования (глубокая копия набора данных)
BaseModel::BaseModel(const BaseModel& other)
    : m_id(noviyId()), m_imya(other.m_imya + "_copy"), m_obuchena(other.m_obuchena)
{
    if (other.m_nabor != nullptr)
    {
        m_nabor = std::make_shared<NaborSMS>(*other.m_nabor);
    }
    std::cout << "[BaseModel] Глубокое копирование базы \"" << m_imya << "\", ID=" << m_id << "\n";
}

// Оператор присваивания с проверкой самоприсваивания через this
BaseModel& BaseModel::operator=(const BaseModel& other)
{
    if (this == &other)
    {
        return *this;
    }

    m_imya = other.m_imya;
    m_obuchena = other.m_obuchena;
    if (other.m_nabor != nullptr)
    {
        m_nabor = std::make_shared<NaborSMS>(*other.m_nabor);
    }
    else
    {
        m_nabor = nullptr;
    }

    return *this;
}

// Виртуальный деструктор
BaseModel::~BaseModel()
{
    std::cout << "[BaseModel] Уничтожена база \"" << m_imya << "\", ID=" << m_id << "\n";
}

// Защищённый метод для наследников
std::string BaseModel::zagolovok() const
{
    std::string nazvanieNabora = (m_nabor != nullptr) ? m_nabor->getNazvanie() : "нет набора";
    return "Модель #" + std::to_string(m_id) + " [" + m_imya + "] (набор: " + nazvanieNabora + ")";
}

// Виртуальный метод описания
std::string BaseModel::opisanie() const
{
    std::string status = m_obuchena ? "обучена" : "не обучена";
    return zagolovok() + ", статус: " + status;
}

// Обучение на привязанном наборе
void BaseModel::obuchit()
{
    if (m_nabor == nullptr || m_nabor->razmer() == 0)
    {
        std::cout << "[BaseModel] ОШИБКА: набор пуст или не задан!\n";
        return;
    }
    m_obuchena = true;
    std::cout << "[BaseModel] \"" << m_imya << "\" обучена на " << m_nabor->razmer() << " SMS\n";
}

// Изменить название привязанного набора (для демонстрации копирования)
void BaseModel::pereimenovatNabor(const std::string& novoeNazvanie)
{
    if (m_nabor != nullptr)
    {
        m_nabor->setNazvanie(novoeNazvanie);
    }
}

std::string BaseModel::getImya() const { return m_imya; }
int BaseModel::getId() const { return m_id; }
bool BaseModel::obuchena() const { return m_obuchena; }
