// Лабораторная работа № 3. Умные указатели в C++
// Студент: Чепуштанов Артём Андреевич, группа ПИ-51

#include "SMS.hpp"
#include "NaborSMS.hpp"
#include "Model.hpp"
#include <iostream>
#include <memory>

int main()
{
    std::cout << "=== Демонстрация работы классов с умными указателями ===\n\n";

    // =====================================================
    // 1. КОМПОЗИЦИЯ: NaborSMS содержит SMS по значению
    // =====================================================
    std::cout << "--- 1. Композиция: NaborSMS содержит SMS ---\n";
    {
        NaborSMS nabor;
        nabor.dobavitSMS("Купите хлеб", "+79001234567", true);
        nabor.dobavitSMS("Привет, как дела?", "+79007654321", false);
        nabor.dobavitSMS("Выиграйте миллион!", "+79001112233", true);
        nabor.pechat();
        std::cout << "Размер набора: " << nabor.razmer() << "\n";
    }
    std::cout << "\n";

    // =====================================================
    // 2. ЕДИНОЛИЧНОЕ ВЛАДЕНИЕ: std::unique_ptr
    // =====================================================
    std::cout << "--- 2. Единоличное владение: std::unique_ptr ---\n";
    {
        std::unique_ptr<Model> model1 = std::make_unique<Model>("NaiveBayes");
        model1->pechat();

        // Передаём владение другому unique_ptr через std::move
        std::unique_ptr<Model> model2 = std::move(model1);
        std::cout << "model1 после std::move пуст: " << (model1 == nullptr ? "да" : "нет") << "\n";
        model2->pechat();
        // При выходе из блока model2 удалится автоматически без delete
    }
    std::cout << "\n";

    // =====================================================
    // 3. РАЗДЕЛЯЕМОЕ ВЛАДЕНИЕ И НАБЛЮДЕНИЕ: shared_ptr и weak_ptr
    // =====================================================
    std::cout << "--- 3. Агрегация через shared_ptr и weak_ptr ---\n";
    {
        Model model("LogisticRegression");

        {
            std::shared_ptr<NaborSMS> obshiyNabor = std::make_shared<NaborSMS>();
            obshiyNabor->dobavitSMS("Скидка 90% только сегодня", "+79009998877", true);
            obshiyNabor->dobavitSMS("Встреча в 15:00", "+79005554433", false);

            std::cout << "Счётчик владельцев (use_count): " << obshiyNabor.use_count() << "\n";

            // Передаём слабую ссылку в модель (use_count не растёт)
            model.podklyuchitNabor(obshiyNabor);
            std::cout << "Счётчик после weak_ptr (use_count): " << obshiyNabor.use_count() << "\n";

            // Набор жив, обучение через lock() проходит успешно
            model.obuchitPoSvyazi();
            model.predskazat("Купите сейчас!");

            // При выходе из этого блока obshiyNabor уничтожится, несмотря на weak_ptr в model
        }

        std::cout << "\n--- После уничтожения shared_ptr пробуем снова обратиться из Model: ---\n";
        model.obuchitPoSvyazi(); // безопасная проверка через lock() увидит, что набор удалён
    }
    std::cout << "\n";

    // =====================================================
    // 4. ДИНАМИЧЕСКИЙ МАССИВ ЧЕРЕЗ std::unique_ptr<SMS[]>
    // =====================================================
    std::cout << "--- 4. Динамический массив через std::unique_ptr<SMS[]> ---\n";
    {
        std::unique_ptr<SMS[]> massiv = std::make_unique<SMS[]>(2);
        massiv[0] = SMS("Спам 1", "+7000", true);
        massiv[1] = SMS("Не спам 1", "+7111", false);

        for (int i = 0; i < 2; ++i)
        {
            massiv[i].pechat();
        }
        // Автоматический вызов деструкторов для элементов массива без delete[]
    }

    std::cout << "\n=== Конец программы ===\n";
    return 0;
}
