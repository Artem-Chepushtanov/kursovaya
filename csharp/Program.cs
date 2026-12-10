using System;
using System.Text;
using static System.Console;
using SpisokModeley = System.Collections.Generic.List<SpamDetector.BaseModel>;

namespace SpamDetector
{
    class Program
    {
        static void Main(string[] args)
        {
            OutputEncoding = Encoding.UTF8;
            WriteLine("=== Лабораторная работа 4: Наследование на C# ===\n");

            // 1. Поверхностная и глубокая копия (MemberwiseClone и Clone)
            WriteLine("--- 1. Поверхностная и глубокая копия ---");
            NaborSMS nabor1 = new NaborSMS("База спама");
            nabor1.DobavitSMS("Скидка 90% только сегодня", "+79009998877", true);

            NaiveBayesModel orig = new NaiveBayesModel("BayesOrig", nabor1, 0.5);

            // Поверхностная копия через MemberwiseClone(): ссылка на Nabor общая
            BaseModel poverkhKopiya = orig.PoverkhnostnayaKopiya();
            poverkhKopiya.PereimenovatNabor("Изменённая база");
            WriteLine("После поверхностной копии оригинал: " + orig.Opisanie());

            // Глубокая копия через Clone(): создаётся свой экземпляр NaborSMS
            BaseModel glubokayaKopiya = orig.Clone();
            glubokayaKopiya.PereimenovatNabor("Своя база клона");
            WriteLine("После Clone() оригинал: " + orig.Opisanie());
            WriteLine("После Clone() клон:     " + glubokayaKopiya.Opisanie() + "\n");

            // 2. Полиморфный список разных наследников (через псевдоним типа SpisokModeley)
            WriteLine("--- 2. Полиморфный список наследников BaseModel ---");
            NaborSMS rabochiyNabor = new NaborSMS("Рабочий набор");
            rabochiyNabor.DobavitSMS("Бесплатный кредит без отказа", "+79000001122", true);

            SpisokModeley modeli = new SpisokModeley();
            modeli.Add(new NaiveBayesModel("BayesPro", rabochiyNabor, 1.5));
            modeli.Add(new RuleModel("StopFilter", rabochiyNabor, "кредит"));

            string testSms = "Оформите бесплатный кредит сегодня!";
            foreach (BaseModel m in modeli)
            {
                m.Obuchit();
                WriteLine(m.Opisanie());
                WriteLine("Вероятность спама: " + m.VeroyatnostSpama(testSms));
            }
            WriteLine();

            // 3. Сравнение объектов по содержимому (Equals и GetHashCode)
            WriteLine("--- 3. Сравнение SMS по содержимому (Equals и GetHashCode) ---");
            SMS sms1 = new SMS("Выиграйте миллион!", "+79001112233", true);
            SMS sms2 = new SMS("Выиграйте миллион!", "+79001112233", false);
            SMS sms3 = new SMS("Привет, как дела?", "+79007654321", false);

            WriteLine("sms1.Equals(sms2) (одинаковый текст и номер): " + sms1.Equals(sms2));
            WriteLine("Хеш sms1 == Хеш sms2: " + (sms1.GetHashCode() == sms2.GetHashCode()));
            WriteLine("sms1.Equals(sms3) (разные сообщения): " + sms1.Equals(sms3) + "\n");

            // 4. Использование this и статических членов
            WriteLine("--- 4. Использование this и статических членов ---");
            orig.OtpravitVZhurnal();
            WriteLine("Всего создано моделей (static): " + BaseModel.VsegoModeley());

            WriteLine("\n=== Конец программы ===");
        }
    }
}
