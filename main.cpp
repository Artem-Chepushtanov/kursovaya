// Лабораторная работа № 7. Контейнеры, алгоритмы и лямбда-функции (C++20)
// Студент: Чепуштанов Артём Андреевич, группа ПИ-51

#include "SMS.hpp"
#include "NaborSMS.hpp"
#include "OcenkaSpama.hpp"
#include "BaseModel.hpp"
#include "NaiveBayesModel.hpp"
#include "RuleModel.hpp"
#include <iostream>
#include <array>
#include <vector>
#include <list>
#include <map>
#include <span>
#include <algorithm>
#include <ranges>
#include <variant>
#include <memory>
#include <string>

// Функция с std::span: принимает и std::vector, и std::array, и их часть без копирования
OcenkaSpama summaOcenok(std::span<const OcenkaSpama> ocenki)
{
    OcenkaSpama itog{ 0, 0 };
    for (const OcenkaSpama o : ocenki)
    {
        itog += o;
    }
    return itog;
}

// Варианты действия спам-фильтра для std::variant
struct Propusk
{
    std::string komu;
};

struct Karantin
{
    std::string prichina;
};

struct Blokirovka
{
    std::string nomer;
    OcenkaSpama risk;
};

using ReshenieFiltra = std::variant<Propusk, Karantin, Blokirovka>;

template <typename... Handlers>
struct Overloaded : Handlers...
{
    using Handlers::operator()...;
};

int main()
{
    std::cout << std::boolalpha;
    std::cout << "=== Лабораторная работа 7: Контейнеры, алгоритмы и лямбды ===\n\n";

    // =====================================================
    // 1. КОНТЕЙНЕРЫ: array, vector, list, map, span
    // =====================================================
    std::cout << "--- 1. Стандартные контейнеры (array, vector, list, map, span) ---\n";

    // std::array: фиксированные базовые тарифы риска
    const std::array<OcenkaSpama, 3> BAZOVYE_OCENKI{
        OcenkaSpama{ 0, 20 }, OcenkaSpama{ 0, 55 }, OcenkaSpama{ 0, 95 }
    };

    // std::vector<std::unique_ptr<BaseModel>>: полиморфный контейнер базового и производных классов
    auto rabochiyNabor = std::make_shared<NaborSMS>("Рабочий набор");
    rabochiyNabor->dobavitSMS("Выиграйте миллион!", "+79001112233", true);
    rabochiyNabor->dobavitSMS("Привет, как дела?", "+79007654321", false);
    rabochiyNabor->dobavitSMS("Акция 90%", "+79009998877", true);

    std::vector<std::unique_ptr<BaseModel>> modeli;
    modeli.push_back(std::make_unique<RuleModel>("StopFilter", rabochiyNabor, "кредит"));
    modeli.push_back(std::make_unique<NaiveBayesModel>("BayesAlpha", rabochiyNabor, 1.0));

    std::cout << "Полиморфный вектор моделей:\n";
    for (const auto& m : modeli)
    {
        std::cout << "  " << *m << "\n";
    }

    // std::list: очередь номеров на модерацию (вставка в конец и удаление из середины)
    std::list<std::string> ocheredProverki{ "+79001112233", "+79007654321", "+79009998877" };
    auto pos = std::ranges::find(ocheredProverki, std::string("+79007654321"));
    if (pos != ocheredProverki.end())
    {
        ocheredProverki.erase(pos); // удалили из середины без сдвига элементов
    }

    // std::map: справочник рисков по номеру отправителя (автоматически отсортирован по ключу)
    std::map<std::string, OcenkaSpama> reytingOtpraviteley{
        { "+79009998877", OcenkaSpama{ 1, 50 } },
        { "+79001112233", OcenkaSpama{ 2, 80 } }
    };
    reytingOtpraviteley["+79005554433"] += OcenkaSpama{ 0, 40 };

    std::cout << "Справочник рисков (std::map):\n";
    for (const auto& [nomer, ocenka] : reytingOtpraviteley)
    {
        std::cout << "  " << nomer << " -> " << ocenka << "\n";
    }

    // std::span: одна функция работает и со std::array, и со std::vector, и со срезом
    std::vector<OcenkaSpama> vektorOcenok{ OcenkaSpama{ 1, 10 }, OcenkaSpama{ 2, 20 }, OcenkaSpama{ 0, 70 } };
    std::cout << "Сумма по std::array: " << summaOcenok(BAZOVYE_OCENKI) << "\n";
    std::cout << "Сумма первых двух элементов std::vector (span::first): " << summaOcenok(std::span{ vektorOcenok }.first(2)) << "\n\n";

    // =====================================================
    // 2. АЛГОРИТМЫ STL (ranges) И ПРЕДСТАВЛЕНИЯ (views)
    // =====================================================
    std::cout << "--- 2. Алгоритмы STL и ленивые представления (views) ---\n";

    // sort: сортируем полиморфный вектор моделей по имени
    std::ranges::sort(modeli, [](const auto& a, const auto& b) {
        return a->getImya() < b->getImya();
    });
    std::cout << "После sort первая модель: " << modeli[0]->getImya() << "\n";

    // find_if: ищем модель по имени
    auto naydena = std::ranges::find_if(modeli, [](const auto& m) {
        return m->getImya() == "StopFilter";
    });
    if (naydena != modeli.end())
    {
        std::cout << "Алгоритм find_if нашёл: " << (*naydena)->getImya() << "\n";
    }

    // min_element и max_element на векторе оценок
    auto minIt = std::ranges::min_element(vektorOcenok);
    auto maxIt = std::ranges::max_element(vektorOcenok);
    std::cout << "min_element: " << *minIt << ", max_element: " << *maxIt << "\n";

    // copy и copy_if: отбираем только спам из рабочего набора
    std::vector<SMS> vseSms;
    std::ranges::copy(rabochiyNabor->getElementy(), std::back_inserter(vseSms));

    std::vector<SMS> tolkoSpam;
    std::ranges::copy_if(vseSms, std::back_inserter(tolkoSpam), [](const SMS& s) {
        return s.etospam();
    });
    std::cout << "copy_if отобрал спам сообщений: " << tolkoSpam.size() << " из " << vseSms.size() << "\n";

    // remove_if + erase: удаляем из копии вектора нормальные (не спам) сообщения
    auto hvost = std::ranges::remove_if(vseSms, [](const SMS& s) {
        return !s.etospam();
    });
    vseSms.erase(hvost.begin(), hvost.end());
    std::cout << "После remove_if + erase осталось спама: " << vseSms.size() << "\n";

    // transform: получаем длины всех спам-сообщений
    std::vector<std::size_t> dliny;
    std::ranges::transform(tolkoSpam, std::back_inserter(dliny), [](const SMS& s) {
        return s.gettekst().size();
    });

    // any_of: проверяем, есть ли среди спама короткие сообщения (<= 20 байт)
    bool estKorotkiy = std::ranges::any_of(tolkoSpam, [](const SMS& s) {
        return s.gettekst().size() <= 20;
    });
    std::cout << "any_of (есть короткий спам <= 20 байт): " << estKorotkiy << "\n";

    // views::filter + views::transform: ленивый конвейер без копирования
    auto nomeraSpamerov = rabochiyNabor->getElementy()
        | std::views::filter([](const SMS& s) { return s.etospam(); })
        | std::views::transform([](const SMS& s) { return s.getotpravitel(); });

    std::cout << "Номера спамеров через std::views: ";
    for (const auto& nomer : nomeraSpamerov)
    {
        std::cout << nomer << " ";
    }
    std::cout << "\n\n";

    // =====================================================
    // 3. std::variant И std::visit
    // =====================================================
    std::cout << "--- 3. Обработка вариантов решения (std::variant + std::visit) ---\n";
    std::vector<ReshenieFiltra> zhurnalResheniy{
        Propusk{ "+79007654321" },
        Karantin{ "Найдено стоп слово" },
        Blokirovka{ "+79001112233", OcenkaSpama{ 2, 80 } }
    };

    for (const auto& reshenie : zhurnalResheniy)
    {
        std::visit(Overloaded{
            [](const Propusk& p) {
                std::cout << "  [Пропуск] Сообщение от " << p.komu << " доставлено\n";
            },
            [](const Karantin& k) {
                std::cout << "  [Карантин] Перемещено в спам: " << k.prichina << "\n";
            },
            [](const Blokirovka& b) {
                std::cout << "  [Блокировка] Номер " << b.nomer << " заблокирован (риск: " << b.risk << ")\n";
            }
        }, reshenie);
    }
    std::cout << "\n";

    // =====================================================
    // 4. ЗАХВАТ ПЕРЕМЕННЫХ ([val], [&ref], [this]) И ОБОБЩЁННАЯ ЛЯМБДА
    // =====================================================
    std::cout << "--- 4. Захват переменных и обобщённая лямбда ---\n";
    double porog = 0.50;
    auto poZnacheniyu = [porog](double p) { return p >= porog; };
    auto poSsylke = [&porog](double p) { return p >= porog; };

    porog = 0.85; // меняем переменную ПОСЛЕ создания лямбд
    std::cout << "Для p=0.70 после смены porog на 0.85:\n";
    std::cout << "  захват по значению [porog] (помнит 0.50): " << poZnacheniyu(0.70) << "\n";
    std::cout << "  захват по ссылке [&porog] (видит 0.85):   " << poSsylke(0.70) << "\n";

    // Захват [this] внутри метода NaborSMS::poschitatKorotkiySpam()
    std::cout << "Короткий спам в наборе (захват [this]): " << rabochiyNabor->poschitatKorotkiySpam() << "\n";

    // Обобщённая лямбда с параметром auto (выводит разные контейнеры)
    auto pechatKonteynera = [](const std::string& zagolovok, const auto& konteyner) {
        std::cout << zagolovok << ": ";
        for (const auto& elem : konteyner)
        {
            std::cout << "[" << elem << "] ";
        }
        std::cout << "\n";
    };

    pechatKonteynera("Обобщённая лямбда (std::list)", ocheredProverki);
    pechatKonteynera("Обобщённая лямбда (std::vector)", vektorOcenok);
    std::cout << "\n";

    // =====================================================
    // 5. std::function В ПОЛЕ КЛАССА BaseModel
    // =====================================================
    std::cout << "--- 5. Поведение в поле std::function ---\n";
    NaiveBayesModel bayes("BayesLambda", rabochiyNabor, 1.0);
    bayes.obuchit();

    std::string pismo = "Акция только сегодня!"; // вероятность 0.70
    bayes.setLyambdaPravilo([](double p) { return p >= 0.50; });
    std::cout << "Лямбда 1 (порог 0.50) для p=0.70: " << (bayes.proveritCherezLyambdu(pismo) ? "СПАМ" : "НЕ СПАМ") << "\n";

    bayes.setLyambdaPravilo([](double p) { return p >= 0.85; });
    std::cout << "Лямбда 2 (порог 0.85) для p=0.70: " << (bayes.proveritCherezLyambdu(pismo) ? "СПАМ" : "НЕ СПАМ") << "\n";

    std::cout << "\n=== Конец программы ===\n";
    return 0;
}
