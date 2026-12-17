// Лабораторная работа № 6. Статический полиморфизм в C++20
// Студент: Чепуштанов Артём Андреевич, группа ПИ-51

#include "SMS.hpp"
#include "NaborSMS.hpp"
#include "OcenkaSpama.hpp"
#include "BaseModel.hpp"
#include "NaiveBayesModel.hpp"
#include "RuleModel.hpp"
#include "SpamTemplates.hpp"
#include <iostream>
#include <memory>
#include <string>

int main()
{
    std::cout << std::boolalpha;
    std::cout << "=== Лабораторная работа 6: Статический полиморфизм (C++20) ===\n\n";

    // =====================================================
    // 1. ПЕРЕГРУЗКА МЕТОДОВ (naytiSMS по номеру и по индексу)
    // =====================================================
    std::cout << "--- 1. Перегрузка методов поиска SMS ---\n";
    {
        NaborSMS nabor("Входящие");
        nabor.dobavitSMS("Выиграйте миллион!", "+79001112233", true);
        nabor.dobavitSMS("Привет, как дела?", "+79007654321", false);

        // Вызов 1: поиск по строке (номеру отправителя)
        const SMS* poNomeru = nabor.naytiSMS(std::string("+79007654321"));
        if (poNomeru != nullptr)
        {
            std::cout << "Найдено по номеру:  " << *poNomeru << "\n";
        }

        // Вызов 2: поиск по числу (индексу в наборе)
        const SMS* poIndeksu = nabor.naytiSMS(0);
        if (poIndeksu != nullptr)
        {
            std::cout << "Найдено по индексу: " << *poIndeksu << "\n";
        }
    }
    std::cout << "\n";

    // =====================================================
    // 2. ПЕРЕГРУЗКА ОПЕРАТОРОВ И ДРУЖЕСТВЕННЫЕ ФУНКЦИИ
    // =====================================================
    std::cout << "--- 2. Перегрузка операторов (+, +=, *, ==, <=>, <<) ---\n";
    {
        // Арифметика и сравнения для значимого класса OcenkaSpama
        OcenkaSpama baza{ 1, 20 };   // 1,20 б.
        OcenkaSpama bonus{ 0, 45 };  // 0,45 б.

        OcenkaSpama itog = baza * 2 + bonus;
        itog += OcenkaSpama{ 0, 15 };
        std::cout << "Итоговая оценка риска: " << itog << "\n";
        std::cout << "Сравнение (baza < itog): " << (baza < itog) << "\n";
        std::cout << "Сравнение (baza == OcenkaSpama{1, 20}): " << (baza == OcenkaSpama{ 1, 20 }) << "\n";

        // Сравнение и дружественный вывод для SMS
        SMS s1("Скидка 90%", "+79009998877", true);
        SMS s2("Скидка 90%", "+79009998877", false);
        SMS s3("Встреча в 18:00", "+79005554433", false);

        std::cout << "s1 == s2 (одинаковый текст и отправитель): " << (s1 == s2) << "\n";
        std::cout << "s1 != s3 (разные сообщения): " << (s1 != s3) << "\n";
        std::cout << "Дружественный вывод SMS: " << s1 << "\n";
    }
    std::cout << "\n";

    // =====================================================
    // 3. ШАБЛОННАЯ ФУНКЦИЯ С КОНЦЕПТОМ (dolyaSpama)
    // =====================================================
    std::cout << "--- 3. Шаблонная функция с концептом ChislovoyTip ---\n";
    {
        // Инстанцирование для int и для double
        std::cout << "Доля спама (int: 3 из 12):      " << dolyaSpama(3, 12) << "%\n";
        std::cout << "Доля спама (double: 1.5 из 6.0): " << dolyaSpama(1.5, 6.0) << "%\n";

        // Вызов с недопустимым типом отклоняется концептом при компиляции:
        // dolyaSpama(std::string("3"), std::string("12"));
        // dolyaSpama(OcenkaSpama{ 1 }, OcenkaSpama{ 4 });
    }
    std::cout << "\n";

    // =====================================================
    // 4. ШАБЛОННЫЙ КЛАСС С КОНЦЕПТОМ (KatalogModeley<T>)
    // =====================================================
    std::cout << "--- 4. Шаблонный класс KatalogModeley<T> ---\n";
    {
        auto nabor = std::make_shared<NaborSMS>("Рабочая база");
        nabor->dobavitSMS("Бесплатный кредит", "+79000001122", true);

        // Первый тип параметра шаблона: NaiveBayesModel
        KatalogModeley<NaiveBayesModel> bayesKatalog("Каталог байесовских моделей");
        bayesKatalog.dobavit(std::make_unique<NaiveBayesModel>("Bayes1", nabor, 1.0));
        bayesKatalog.dobavit(std::make_unique<NaiveBayesModel>("Bayes2", nabor, 0.5));

        std::cout << bayesKatalog.getNazvanie() << ", количество: " << bayesKatalog.razmer() << "\n";
        std::cout << "Элемент: " << bayesKatalog[0] << "\n";

        // Второй тип параметра шаблона: BaseModel
        KatalogModeley<BaseModel> obshiyKatalog("Общий каталог всех моделей");
        obshiyKatalog.dobavit(std::make_unique<RuleModel>("StopFilter", nabor, "кредит"));

        // Вызов шаблонного метода perenestiIz<NaiveBayesModel>
        obshiyKatalog.perenestiIz(bayesKatalog);

        std::cout << "После переноса в \"" << obshiyKatalog.getNazvanie() << "\": "
                  << obshiyKatalog.razmer() << " шт. (в bayesKatalog осталось: "
                  << bayesKatalog.razmer() << ")\n";

        for (std::size_t i = 0; i < obshiyKatalog.razmer(); ++i)
        {
            std::cout << "  [" << i << "] " << obshiyKatalog[i] << "\n";
        }
    }

    std::cout << "\n=== Конец программы ===\n";
    return 0;
}
