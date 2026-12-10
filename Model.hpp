#pragma once
#include "NaborSMS.hpp"
#include <string>
#include <cstddef>
#include <memory>

// Модель (агрегация: использует NaborSMS, но не владеет им)
class Model
{
public:
    // Конструктор с параметрами
    Model(const std::string& imya);
    // Деструктор
    ~Model();

    // Содержательные методы
    void obuchit(const NaborSMS& nabor);                        // обучить по ссылке
    void podklyuchitNabor(const std::shared_ptr<NaborSMS>& nabor); // запомнить слабую ссылку (weak_ptr)
    void obuchitPoSvyazi();                                     // обучить, проверив через weak_ptr::lock()
    void predskazat(const std::string& tekst) const;            // предсказать для текста
    void pechat() const;                                        // вывести состояние модели

    // Проверка: обучена ли модель
    bool obuchena() const;

private:
    std::string m_imya;                 // название модели
    bool m_obuchena;                    // true = обучена, false = нет
    std::size_t m_obuchenaNa;           // на скольких SMS обучена
    std::weak_ptr<NaborSMS> m_nabor;    // слабая ссылка на набор (не продлевает жизнь)
};
