// Лабораторная работа № 4. Наследование и полиморфизм в C++
// Студент: Чепуштанов Артём Андреевич, группа ПИ-51

#include "SMS.hpp"
#include "NaborSMS.hpp"
#include "BaseModel.hpp"
#include "NaiveBayesModel.hpp"
#include "RuleModel.hpp"
#include <iostream>
#include <vector>
#include <memory>
#include <string>

int main()
{
    std::cout << "=== Лабораторная работа 4: Наследование в C++ ===\n\n";

    // =====================================================
    // 1. ПОРЯДОК КОНСТРУКТОРОВ И ВИРТУАЛЬНЫЙ ДЕСТРУКТОР
    // =====================================================
    std::cout << "--- 1. Конструкторы и виртуальный деструктор ---\n";
    {
        auto nabor = std::make_shared<NaborSMS>("Обучающий набор 1");
        nabor->dobavitSMS("Выиграйте приз прямо сейчас!", "+79001112233", true);
        nabor->dobavitSMS("Привет, как дела?", "+79007654321", false);

        // Уничтожение наследника через указатель на базовый класс
        std::unique_ptr<BaseModel> ptr = std::make_unique<NaiveBayesModel>("Bayes1", nabor, 1.0);
        ptr->obuchit();
        std::cout << ptr->opisanie() << "\n";
        std::cout << "Удаляем объект через unique_ptr<BaseModel>:\n";
        ptr.reset();
    }
    std::cout << "\n";

    // =====================================================
    // 2. ПОВЕРХНОСТНАЯ И ГЛУБОКАЯ КОПИЯ (Clone)
    // =====================================================
    std::cout << "--- 2. Поверхностная и глубокая копия ---\n";
    {
        auto obshiyNabor = std::make_shared<NaborSMS>("База спама");
        obshiyNabor->dobavitSMS("Скидка 90% только сегодня", "+79009998877", true);

        // Поверхностная копия: две модели делят один shared_ptr<NaborSMS>
        NaiveBayesModel orig("BayesOrig", obshiyNabor, 0.5);
        RuleModel sosed("RuleSosed", obshiyNabor, "Скидка");

        sosed.pereimenovatNabor("Изменённая база");
        std::cout << "Поверхностная копия (оригинал видит изменение): " << orig.opisanie() << "\n";

        // Глубокая копия через виртуальный метод Clone()
        std::unique_ptr<BaseModel> glubokayaKopiya = orig.Clone();
        glubokayaKopiya->pereimenovatNabor("Своя база клона");
        std::cout << "После Clone() оригинал: " << orig.opisanie() << "\n";
        std::cout << "После Clone() клон:     " << glubokayaKopiya->opisanie() << "\n";
    }
    std::cout << "\n";

    // =====================================================
    // 3. МАССИВ РАЗНЫХ НАСЛЕДНИКОВ ЧЕРЕЗ БАЗОВЫЙ УКАЗАТЕЛЬ
    // =====================================================
    std::cout << "--- 3. Полиморфный массив std::unique_ptr<BaseModel> ---\n";
    {
        auto nabor = std::make_shared<NaborSMS>("Рабочий набор");
        nabor->dobavitSMS("Бесплатный кредит без отказа", "+79000001122", true);

        std::vector<std::unique_ptr<BaseModel>> modeli;
        modeli.push_back(std::make_unique<NaiveBayesModel>("BayesPro", nabor, 1.5));
        modeli.push_back(std::make_unique<RuleModel>("StopFilter", nabor, "кредит"));

        std::string testSms = "Оформите бесплатный кредит сегодня!";
        for (const auto& m : modeli)
        {
            m->obuchit();
            std::cout << m->opisanie() << "\n";
            std::cout << "Вероятность спама: " << m->veroyatnostSpama(testSms) << "\n";
        }
    }
    std::cout << "\n";

    // =====================================================
    // 4. РАБОТА СО СТРОКАМИ (std::string), THIS И СТАТИКА
    // =====================================================
    std::cout << "--- 4. Строки (std::string), this и статические члены ---\n";
    {
        std::string otpravitel = "+79005554433";
        std::string tekst = "Срочно: Выиграйте миллион рублей!";

        // Конкатенация
        std::string polnoeSms = "[" + otpravitel + "] " + tekst;
        std::cout << "Конкатенация: " << polnoeSms << "\n";

        // Поиск (find) и выделение подстроки (substr)
        std::size_t pos = tekst.find("Выиграйте");
        if (pos != std::string::npos)
        {
            std::string naydennoe = tekst.substr(pos, 18); // 9 кириллических букв по 2 байта в UTF-8
            std::cout << "Найдена подстрока: " << naydennoe << "\n";
        }

        // Сравнение строк
        std::string etalon = "+79005554433";
        if (otpravitel == etalon)
        {
            std::cout << "Сравнение: отправитель совпадает с эталоном\n";
        }

        // Проверка this (самоприсваивание и передача *this)
        auto nabor = std::make_shared<NaborSMS>("Тестовый набор");
        NaiveBayesModel nb("BayesThis", nabor, 1.0);
        nb = nb; // проверка самоприсваивания (this == &other)
        nb.otpravitVZhurnal(); // передача *this

        // Статический метод
        std::cout << "Всего создано моделей за время работы (static): " << BaseModel::vsegoModeley() << "\n";
    }

    std::cout << "\n=== Конец программы ===\n";
    return 0;
}

