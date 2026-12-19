#pragma once
#include "NaborSMS.hpp"
#include "IPorogStrategiya.hpp"
#include <string>
#include <memory>
#include <iostream>
#include <functional>

// Абстрактный базовый класс модели обнаружения спама
class BaseModel
{
private:
    inline static int s_schetchik{ 0 };
    int m_id;
    std::string m_imya;
    std::shared_ptr<NaborSMS> m_nabor;
    std::unique_ptr<IPorogStrategiya> m_strategiya;
    std::function<bool(double)> m_lyambdaPravilo; // поведение в поле std::function (ЛР 7)

protected:
    std::string zagolovok() const;
    std::shared_ptr<NaborSMS> getNabor() const;

    BaseModel(const BaseModel& other);
    BaseModel(BaseModel&& other) noexcept = default;
    BaseModel& operator=(const BaseModel& other);
    BaseModel& operator=(BaseModel&& other) noexcept = default;

public:
    static int noviyId();
    static int vsegoModeley();

    BaseModel();
    BaseModel(const std::string& imya, std::shared_ptr<NaborSMS> nabor);
    virtual ~BaseModel() noexcept;

    virtual double veroyatnostSpama(const std::string& tekst) const = 0;
    virtual bool gotovaKRabote() const = 0;
    virtual std::unique_ptr<BaseModel> Clone() const = 0;

    virtual std::string opisanie() const;
    std::string kategoriya() const;

    // Конфигурирование через объект поведения (ЛР 5)
    void setStrategiya(std::unique_ptr<IPorogStrategiya> novayaStrategiya);
    bool proveritTekst(const std::string& tekst) const;

    // Конфигурирование через std::function в поле (ЛР 7)
    void setLyambdaPravilo(std::function<bool(double)> pravilo);
    bool proveritCherezLyambdu(const std::string& tekst) const;

    void pereimenovatNabor(const std::string& novoeNazvanie);
    std::string getImya() const;
    int getId() const;
};

std::ostream& operator<<(std::ostream& out, const BaseModel& model);
