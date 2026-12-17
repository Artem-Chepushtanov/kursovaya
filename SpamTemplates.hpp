#pragma once
#include "BaseModel.hpp"
#include <concepts>
#include <stdexcept>
#include <string>
#include <vector>
#include <memory>
#include <utility>
#include <cstddef>

// Концепт 1: ограничение на числовые типы данных (целые или с плавающей точкой)
template <typename T>
concept ChislovoyTip = std::integral<T> || std::floating_point<T>;

// Шаблонная функция с концептом: вычисление доли спама в процентах
template <ChislovoyTip T>
double dolyaSpama(T spamCount, T totalCount)
{
    if (totalCount == 0)
    {
        throw std::invalid_argument("Общее количество сообщений не может быть равно нулю");
    }
    return 100.0 * static_cast<double>(spamCount) / static_cast<double>(totalCount);
}

// Шаблонный класс с концептом: каталог моделей (только наследники BaseModel)
template <typename T>
    requires std::derived_from<T, BaseModel>
class KatalogModeley
{
private:
    std::string m_nazvanie;
    std::vector<std::unique_ptr<T>> m_elementy;

public:
    explicit KatalogModeley(const std::string& nazvanie)
        : m_nazvanie(nazvanie)
    {}

    // Обычные (нешаблонные) методы
    void dobavit(std::unique_ptr<T> model)
    {
        m_elementy.push_back(std::move(model));
    }

    std::size_t razmer() const
    {
        return m_elementy.size();
    }

    const std::string& getNazvanie() const
    {
        return m_nazvanie;
    }

    T& operator[](std::size_t indeks)
    {
        return *m_elementy.at(indeks);
    }

    const T& operator[](std::size_t indeks) const
    {
        return *m_elementy.at(indeks);
    }

    std::vector<std::unique_ptr<T>> osvoboditVse()
    {
        return std::exchange(m_elementy, {});
    }

    // Шаблонный метод со своим параметром шаблона U (перенос из более узкого каталога в общий)
    template <typename U>
        requires std::derived_from<U, T>
    void perenestiIz(KatalogModeley<U>& drugoy)
    {
        for (auto& item : drugoy.osvoboditVse())
        {
            m_elementy.push_back(std::move(item));
        }
    }
};
