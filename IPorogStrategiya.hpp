#pragma once
#include <string>

// Интерфейс стратегии принятия решения: считать ли сообщение спамом по вероятности
class IPorogStrategiya
{
public:
    virtual ~IPorogStrategiya() = default;

    virtual bool etoSpam(double veroyatnost) const = 0;
    virtual std::string nazvanieRezhima() const = 0;
};

// Первая реализация: обычный режим (порог срабатывания 0.5)
class ObychniyPorog : public IPorogStrategiya
{
public:
    bool etoSpam(double veroyatnost) const override
    {
        return veroyatnost >= 0.5;
    }

    std::string nazvanieRezhima() const override
    {
        return "Обычный (порог 0.50)";
    }
};

// Вторая реализация: строгий режим (порог срабатывания 0.85, меньше ложных срабатываний)
class StrogiyPorog : public IPorogStrategiya
{
public:
    bool etoSpam(double veroyatnost) const override
    {
        return veroyatnost >= 0.85;
    }

    std::string nazvanieRezhima() const override
    {
        return "Строгий (порог 0.85)";
    }
};
