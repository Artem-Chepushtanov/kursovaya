using System;
using System.Collections.Generic;
using System.Text;
using static System.Console;

namespace SpamDetector
{
    class Program
    {
        static void PodgotovitCherezInterfeys(IObuchaemaya obyekt)
        {
            if (!obyekt.Obuchena)
            {
                obyekt.Obuchit();
            }
        }

        static void Main(string[] args)
        {
            OutputEncoding = Encoding.UTF8;
            WriteLine("=== Лабораторная работа 5: Полиморфизм на C# ===\n");

            // 1. Работа через интерфейс IObuchaemaya (два разных класса)
            WriteLine("--- 1. Интерфейс IObuchaemaya ---");
            NaborSMS nabor1 = new NaborSMS("Обучающая выборка");
            nabor1.DobavitSMS("Выиграйте приз прямо сейчас!", "+79001112233", true);
            nabor1.DobavitSMS("Привет, как дела?", "+79007654321", false);

            NaiveBayesModel bayes1 = new NaiveBayesModel("Bayes1", nabor1, 1.0);
            PodgotovitCherezInterfeys(nabor1);
            PodgotovitCherezInterfeys(bayes1);
            WriteLine();

            // 2. Раннее (new) и позднее (override) связывание
            WriteLine("--- 2. Раннее и позднее связывание ---");
            BaseModel baseRef = bayes1;
            WriteLine("Невиртуальный метод (раннее связывание):  " + baseRef.Kategoriya());
            WriteLine("Виртуальный метод (позднее связывание):   " + baseRef.Opisanie() + "\n");

            // 3. Проверка типа через is и as
            WriteLine("--- 3. Проверка типа через is и as ---");
            List<BaseModel> modeli = new List<BaseModel>();
            modeli.Add(new NaiveBayesModel("BayesPro", nabor1, 1.5));
            modeli.Add(new RuleModel("StopFilter", nabor1, "кредит"));

            foreach (BaseModel m in modeli)
            {
                if (m is IObuchaemaya obuchaemaya)
                {
                    WriteLine("[is] Модель \"" + m.Imya + "\" поддерживает обучение:");
                    obuchaemaya.Obuchit();
                }
                else
                {
                    var probniy = m as IObuchaemaya;
                    WriteLine("[as] Модель \"" + m.Imya + "\" не реализует IObuchaemaya (as вернул null: " + (probniy == null) + ")");
                }
            }
            WriteLine();

            // 4. Стандартный интерфейс IComparable<NaborSMS> (сортировка по размеру)
            WriteLine("--- 4. Сортировка наборов через IComparable ---");
            NaborSMS malenkiy = new NaborSMS("Малый набор");
            malenkiy.DobavitSMS("Тест 1", "+7001", false);

            NaborSMS bolshoy = new NaborSMS("Большой набор");
            bolshoy.DobavitSMS("Тест 1", "+7001", false);
            bolshoy.DobavitSMS("Тест 2", "+7002", true);
            bolshoy.DobavitSMS("Тест 3", "+7003", true);

            NaborSMS[] nabory = new NaborSMS[] { bolshoy, malenkiy, nabor1 };
            Array.Sort(nabory);
            foreach (NaborSMS n in nabory)
            {
                WriteLine("Набор \"" + n.Nazvanie + "\": " + n.Razmer + " SMS");
            }
            WriteLine();

            // 5. Динамическое конфигурирование стратегии порога
            WriteLine("--- 5. Динамическое конфигурирование стратегии ---");
            string pismo = "Акция только для постоянных клиентов!";
            WriteLine("Текст: \"" + pismo + "\" (вероятность = " + bayes1.VeroyatnostSpama(pismo) + ")");
            WriteLine("Режим 1: " + bayes1.Opisanie() + " -> " + (bayes1.ProveritTekst(pismo) ? "СПАМ" : "НЕ СПАМ"));

            bayes1.SetStrategiya(new StrogiyPorog());
            WriteLine("Режим 2: " + bayes1.Opisanie() + " -> " + (bayes1.ProveritTekst(pismo) ? "СПАМ" : "НЕ СПАМ") + "\n");

            // 6. Исключения и блок finally
            WriteLine("--- 6. Обработка исключений и блок finally ---");
            NaborSMS pustoyNabor = new NaborSMS("Пустой набор");
            NaiveBayesModel modelErr = new NaiveBayesModel("BayesErr", pustoyNabor, 1.0);

            try
            {
                WriteLine("Попытка 1: проверка текста на необученной модели...");
                modelErr.ProveritTekst("Привет!");
            }
            catch (ModelNeObuchenaException e)
            {
                WriteLine("[Перехвачено ModelNeObuchenaException] " + e.Message);
            }
            finally
            {
                WriteLine("[finally] Блок завершения первой проверки выполнен.");
            }

            try
            {
                WriteLine("Попытка 2: обучение на пустом наборе...");
                modelErr.Obuchit();
            }
            catch (OshibkaObucheniyaException e)
            {
                WriteLine("[Перехвачено OshibkaObucheniyaException] " + e.Message);
            }
            finally
            {
                WriteLine("[finally] Блок завершения второй проверки выполнен.");
            }

            WriteLine("\n=== Конец программы ===");
        }
    }
}
