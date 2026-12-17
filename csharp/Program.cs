using System;
using System.Numerics;
using System.Text;
using static System.Console;

namespace SpamDetector
{
    class Program
    {
        // Обобщённый метод с ограничением INumber<T> (.NET 7+)
        static double DolyaSpama<T>(T spamCount, T totalCount) where T : INumber<T>
        {
            if (totalCount == T.Zero)
            {
                throw new ArgumentException("Общее количество сообщений не может быть равно нулю");
            }
            return 100.0 * double.CreateChecked(spamCount) / double.CreateChecked(totalCount);
        }

        static void Main(string[] args)
        {
            OutputEncoding = Encoding.UTF8;
            WriteLine("=== Лабораторная работа 6: Статический полиморфизм на C# ===\n");

            // 1. Перегрузка методов и модификатор internal (аналог friend)
            WriteLine("--- 1. Перегрузка методов поиска SMS и internal ---");
            NaborSMS nabor = new NaborSMS("Входящие");
            nabor.DobavitSMS("Выиграйте миллион!", "+79001112233", true);
            nabor.DobavitSMS("Привет, как дела?", "+79007654321", false);

            SMS? poNomeru = nabor.NaytiSMS("+79007654321");
            if (poNomeru != null)
            {
                WriteLine("Найдено по номеру:  " + poNomeru);
            }

            SMS? poIndeksu = nabor.NaytiSMS(0);
            if (poIndeksu != null)
            {
                WriteLine("Найдено по индексу: " + poIndeksu);
            }

            WriteLine("Вызов internal метода внутри сборки: " + nabor.SluzhebnayaSvodka() + "\n");

            // 2. Перегрузка операторов (+, *, ==, !=, <, >)
            WriteLine("--- 2. Перегрузка операторов для значимого типа OcenkaSpama ---");
            OcenkaSpama baza = new OcenkaSpama(1, 20);
            OcenkaSpama bonus = new OcenkaSpama(0, 45);
            OcenkaSpama itog = baza * 2 + bonus + new OcenkaSpama(0, 15);

            WriteLine("Итоговая оценка риска: " + itog);
            WriteLine("Сравнение (baza < itog): " + (baza < itog));
            WriteLine("Сравнение (baza == new OcenkaSpama(1, 20)): " + (baza == new OcenkaSpama(1, 20)));
            WriteLine("Сравнение (baza != itog): " + (baza != itog) + "\n");

            // 3. Обобщённый метод с ограничением INumber<T>
            WriteLine("--- 3. Обобщённый метод DolyaSpama<T> where T : INumber<T> ---");
            WriteLine("Доля спама (int: 3 из 12):      " + DolyaSpama(3, 12) + "%");
            WriteLine("Доля спама (double: 1,5 из 6,0): " + DolyaSpama(1.5, 6.0) + "%\n");

            // 4. Обобщённый класс KatalogModeley<T> where T : BaseModel
            WriteLine("--- 4. Обобщённый класс KatalogModeley<T> ---");
            NaborSMS rabochiyNabor = new NaborSMS("Рабочая база");
            rabochiyNabor.DobavitSMS("Бесплатный кредит", "+79000001122", true);

            KatalogModeley<NaiveBayesModel> bayesKatalog = new KatalogModeley<NaiveBayesModel>("Каталог байесовских моделей");
            bayesKatalog.Dobavit(new NaiveBayesModel("Bayes1", rabochiyNabor, 1.0));
            bayesKatalog.Dobavit(new NaiveBayesModel("Bayes2", rabochiyNabor, 0.5));

            WriteLine(bayesKatalog.Nazvanie + ", количество: " + bayesKatalog.Razmer);
            WriteLine("Элемент: " + bayesKatalog[0].Opisanie());

            KatalogModeley<BaseModel> obshiyKatalog = new KatalogModeley<BaseModel>("Общий каталог всех моделей");
            obshiyKatalog.Dobavit(new RuleModel("StopFilter", rabochiyNabor, "кредит"));

            // Вызов обобщённого метода PerenestiIz<NaiveBayesModel>
            obshiyKatalog.PerenestiIz(bayesKatalog);

            WriteLine("После переноса в \"" + obshiyKatalog.Nazvanie + "\": " + obshiyKatalog.Razmer + " шт. (в bayesKatalog осталось: " + bayesKatalog.Razmer + ")");
            for (int i = 0; i < obshiyKatalog.Razmer; i++)
            {
                WriteLine("  [" + i + "] " + obshiyKatalog[i].Opisanie());
            }

            WriteLine("\n=== Конец программы ===");
        }
    }
}
