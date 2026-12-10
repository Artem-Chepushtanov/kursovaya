#pragma once
#include "NaborSMS.hpp"
#include <string>
#include <memory>

// Абстрактный базовый класс модели обнаружения спама
class BaseModel
{
private:
    inline static int s_schetchik{ 0 }; // общий счётчик созданных моделей
    int m_id;                           // уникальный номер модели
    std::string m_imya;                 // название модели
    bool m_obuchena;                    // флаг обученности
    std::shared_ptr<NaborSMS> m_nabor;  // разделяемый набор данных

protected:
    // Вспомогательный метод для наследников (снаружи не доступен)
    std::string zagolovok() const;

    // Защищённый конструктор копирования (защита от срезки, делает глубокую копию набора)
    BaseModel(const BaseModel& other);

    // Защищённый конструктор перемещения и операторы присваивания (правило пяти)
    BaseModel(BaseModel&& other) noexcept = default;
    BaseModel& operator=(const BaseModel& other);
    BaseModel& operator=(BaseModel&& other) noexcept = default;

public:
    // Статический метод генерации следующего номера
    static int noviyId();
    static int vsegoModeley();

    // Конструктор по умолчанию и с параметрами
    BaseModel();
    BaseModel(const std::string& imya, std::shared_ptr<NaborSMS> nabor);

    // Виртуальный деструктор (обязателен для базового класса)
    virtual ~BaseModel();

    // Чисто виртуальные методы (делают класс абстрактным)
    virtual double veroyatnostSpama(const std::string& tekst) const = 0;
    virtual std::unique_ptr<BaseModel> Clone() const = 0;

    // Виртуальный метод с базовой реализацией
    virtual std::string opisanie() const;

    // Обычные методы работы с набором и состоянием
    void obuchit();
    void pereimenovatNabor(const std::string& novoeNazvanie);
    std::string getImya() const;
    int getId() const;
    bool obuchena() const;
};
