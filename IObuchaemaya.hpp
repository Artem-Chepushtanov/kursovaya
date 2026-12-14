#pragma once

// Интерфейс для объектов, которые поддерживают обучение (без полей, только контракт)
class IObuchaemaya
{
public:
    virtual ~IObuchaemaya() = default;

    virtual void obuchit() = 0;
    virtual void sbrositObuchenie() = 0;
    virtual bool obuchena() const = 0;
};
