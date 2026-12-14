// Лабораторная работа № 5. Полиморфизм и исключения в C++
// Студент: Чепуштанов Артём Андреевич, группа ПИ-51

#include "SMS.hpp"
#include "NaborSMS.hpp"
#include "IObuchaemaya.hpp"
#include "IPorogStrategiya.hpp"
#include "SpamExceptions.hpp"
#include "BaseModel.hpp"
#include "NaiveBayesModel.hpp"
#include "RuleModel.hpp"
#include <iostream>
#include <vector>
#include <memory>
#include <string>

// Функция работает только через интерфейс IObuchaemaya (не знает конкретных классов)
void podgotovitCherezInterfeys(IObuchaemaya& obyekt)
{
    if (!obyekt.obuchena())
    {
        obyekt.obuchit();
    }
}

// Проверка типа во время выполнения через dynamic_cast
void zapustitObuchenieEsliMozhno(BaseModel& model)
{
    if (IObuchaemaya* obuchaemaya = dynamic_cast<IObuchaemaya*>(&model))
    {
        std::cout << "[dynamic_cast] Модель \"" << model.getImya() << "\" поддерживает обучение:\n";
        obuchaemaya->obuchit();
    }
    else
    {
        std::cout << "[dynamic_cast] Модель \"" << model.getImya() << "\" не требует обучения (работает по правилам)\n";
    }
}

int main()
{
    std::cout << "=== Лабораторная работа 5: Полиморфизм в C++ ===\n\n";

    // =====================================================
    // 1. ИНТЕРФЕЙС IObuchaemaya (ДВА РАЗНЫХ КЛАССА)
    // =====================================================
    std::cout << "--- 1. Работа через интерфейс IObuchaemaya ---\n";
    {
        auto nabor = std::make_shared<NaborSMS>("Обучающая выборка");
        nabor->dobavitSMS("Выиграйте приз прямо сейчас!", "+79001112233", true);
        nabor->dobavitSMS("Привет, как дела?", "+79007654321", false);

        NaiveBayesModel bayes("Bayes1", nabor, 1.0);

        // Передаём в одну функцию объекты разных классов (NaborSMS и NaiveBayesModel)
        podgotovitCherezInterfeys(*nabor);
        podgotovitCherezInterfeys(bayes);
    }
    std::cout << "\n";

    // =====================================================
    // 2. РАННЕЕ И ПОЗДНЕЕ СВЯЗЫВАНИЕ
    // =====================================================
    std::cout << "--- 2. Раннее и позднее связывание ---\n";
    {
        auto nabor = std::make_shared<NaborSMS>("Набор 2");
        nabor->dobavitSMS("Спам тест", "+7000", true);

        std::unique_ptr<BaseModel> basePtr = std::make_unique<NaiveBayesModel>("BayesLink", nabor, 1.0);

        // Раннее связывание: невиртуальный метод выбирается по типу указателя (BaseModel)
        std::cout << "Невиртуальный метод (раннее связывание):  " << basePtr->kategoriya() << "\n";

        // Позднее связывание: виртуальный метод выбирается по реальному типу (NaiveBayesModel)
        std::cout << "Виртуальный метод (позднее связывание):   " << basePtr->opisanie() << "\n";
    }
    std::cout << "\n";

    // =====================================================
    // 3. ПРОВЕРКА ТИПА ЧЕРЕЗ dynamic_cast
    // =====================================================
    std::cout << "--- 3. Проверка типа через dynamic_cast ---\n";
    {
        auto nabor = std::make_shared<NaborSMS>("Рабочий набор");
        nabor->dobavitSMS("Бесплатный кредит", "+79000001122", true);

        std::vector<std::unique_ptr<BaseModel>> modeli;
        modeli.push_back(std::make_unique<NaiveBayesModel>("BayesPro", nabor, 1.5));
        modeli.push_back(std::make_unique<RuleModel>("StopFilter", nabor, "кредит"));

        for (const auto& m : modeli)
        {
            zapustitObuchenieEsliMozhno(*m);
        }
    }
    std::cout << "\n";

    // =====================================================
    // 4. ДИНАМИЧЕСКОЕ КОНФИГУРИРОВАНИЕ (ОБЪЕКТ ПОВЕДЕНИЯ)
    // =====================================================
    std::cout << "--- 4. Динамическое конфигурирование стратегии порога ---\n";
    {
        auto nabor = std::make_shared<NaborSMS>("База акций");
        nabor->dobavitSMS("Акция на все товары", "+79005556677", true);

        NaiveBayesModel model("BayesConfig", nabor, 1.0);
        model.obuchit();

        std::string pismo = "Акция только для постоянных клиентов!";
        std::cout << "Текст: \"" << pismo << "\" (вероятность спама = " << model.veroyatnostSpama(pismo) << ")\n";

        // Сначала стоит ObychniyPorog (0.50)
        std::cout << "Режим 1: " << model.opisanie() << "\n";
        std::cout << "Результат проверки: " << (model.proveritTekst(pismo) ? "СПАМ" : "НЕ СПАМ") << "\n";

        // Динамически меняем поведение на StrogiyPorog (0.85)
        model.setStrategiya(std::make_unique<StrogiyPorog>());
        std::cout << "Режим 2: " << model.opisanie() << "\n";
        std::cout << "Результат проверки: " << (model.proveritTekst(pismo) ? "СПАМ" : "НЕ СПАМ") << "\n";
    }
    std::cout << "\n";

    // =====================================================
    // 5. ИСКЛЮЧЕНИЯ (try / catch / throw)
    // =====================================================
    std::cout << "--- 5. Обработка исключений предметной области ---\n";
    {
        auto pustoyNabor = std::make_shared<NaborSMS>("Пустой набор");
        NaiveBayesModel model("BayesErr", pustoyNabor, 1.0);

        // Попытка 1: предсказание на необученной модели (ModelNeObuchena)
        try
        {
            std::cout << "Пробуем проверить текст на необученной модели...\n";
            model.proveritTekst("Привет!");
        }
        catch (const ModelNeObuchena& e)
        {
            std::cout << "[Перехвачено ModelNeObuchena] " << e.what() << "\n";
        }
        catch (const std::exception& e)
        {
            std::cout << "[Перехвачено std::exception] " << e.what() << "\n";
        }

        // Попытка 2: обучение на пустом наборе (OshibkaObucheniya)
        try
        {
            std::cout << "Пробуем обучить модель на пустом наборе...\n";
            model.obuchit();
        }
        catch (const OshibkaObucheniya& e)
        {
            std::cout << "[Перехвачено OshibkaObucheniya] " << e.what() << "\n";
        }
        catch (const std::exception& e)
        {
            std::cout << "[Перехвачено std::exception] " << e.what() << "\n";
        }
    }

    std::cout << "\n=== Конец программы ===\n";
    return 0;
}
