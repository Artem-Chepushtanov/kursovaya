#pragma once
#include <stdexcept>
#include <string>

// Исключение времени выполнения: ошибка при обучении на пустом наборе
class OshibkaObucheniya : public std::runtime_error
{
public:
    explicit OshibkaObucheniya(const std::string& soobshchenie)
        : std::runtime_error("Ошибка обучения: " + soobshchenie)
    {}
};

// Логическое исключение: вызов проверки текста на необученной модели
class ModelNeObuchena : public std::logic_error
{
public:
    explicit ModelNeObuchena(const std::string& imyaModeli)
        : std::logic_error("Модель \"" + imyaModeli + "\" ещё не обучена")
    {}
};
