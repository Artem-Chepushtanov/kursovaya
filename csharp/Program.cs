using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using static System.Console;

namespace SpamDetector
{
    // Варианты действия фильтра: аналог std::variant в C#
    public abstract record ReshenieFiltra;
    public record Propusk(string Komu) : ReshenieFiltra;
    public record Karantin(string Prichina) : ReshenieFiltra;
    public record Blokirovka(string Nomer, OcenkaSpama Risk) : ReshenieFiltra;

    class Program
    {
        // Функция с ReadOnlySpan<T> (аналог std::span<const T>)
        static OcenkaSpama SummaOcenok(ReadOnlySpan<OcenkaSpama> ocenki)
        {
            OcenkaSpama itog = new OcenkaSpama(0, 0);
            foreach (OcenkaSpama o in ocenki)
            {
                itog = itog + o;
            }
            return itog;
        }

        // Обобщённый метод вместо обобщённой лямбды C++
        static void PechatKonteynera<T>(string zagolovok, IEnumerable<T> kollektsiya)
        {
            Write(zagolovok + ": ");
            foreach (T elem in kollektsiya)
            {
                Write("[" + elem + "] ");
            }
            WriteLine();
        }

        static void Main(string[] args)
        {
            OutputEncoding = Encoding.UTF8;
            WriteLine("=== Лабораторная работа 7: Коллекции, LINQ и лямбды на C# ===\n");

            // 1. Коллекции: массив, List, LinkedList, SortedDictionary, ReadOnlySpan
            WriteLine("--- 1. Коллекции .NET и ReadOnlySpan ---");
            OcenkaSpama[] bazovyeOcenki = {
                new OcenkaSpama(0, 20), new OcenkaSpama(0, 55), new OcenkaSpama(0, 95)
            };

            NaborSMS rabochiyNabor = new NaborSMS("Рабочий набор");
            rabochiyNabor.DobavitSMS("Выиграйте миллион!", "+79001112233", true);
            rabochiyNabor.DobavitSMS("Привет, как дела?", "+79007654321", false);
            rabochiyNabor.DobavitSMS("Акция 90%", "+79009998877", true);

            List<BaseModel> modeli = new List<BaseModel>
            {
                new RuleModel("StopFilter", rabochiyNabor, "кредит"),
                new NaiveBayesModel("BayesAlpha", rabochiyNabor, 1.0)
            };

            WriteLine("Полиморфный List<BaseModel>:");
            foreach (BaseModel m in modeli)
            {
                WriteLine("  " + m.Opisanie());
            }

            LinkedList<string> ocheredProverki = new LinkedList<string>(new[] { "+79001112233", "+79007654321", "+79009998877" });
            ocheredProverki.Remove("+79007654321");

            SortedDictionary<string, OcenkaSpama> reytingOtpraviteley = new SortedDictionary<string, OcenkaSpama>
            {
                { "+79009998877", new OcenkaSpama(1, 50) },
                { "+79001112233", new OcenkaSpama(2, 80) }
            };
            reytingOtpraviteley["+79005554433"] = new OcenkaSpama(0, 40);

            WriteLine("Справочник рисков (SortedDictionary):");
            foreach (var para in reytingOtpraviteley)
            {
                WriteLine("  " + para.Key + " -> " + para.Value);
            }

            OcenkaSpama[] massivOcenok = { new OcenkaSpama(1, 10), new OcenkaSpama(2, 20), new OcenkaSpama(0, 70) };
            WriteLine("Сумма по массиву (ReadOnlySpan): " + SummaOcenok(bazovyeOcenki));
            WriteLine("Сумма среза первых двух элементов (Slice): " + SummaOcenok(massivOcenok.AsSpan(0, 2)) + "\n");

            // 2. Методы коллекций и LINQ
            WriteLine("--- 2. Методы коллекций и LINQ ---");
            modeli.Sort((a, b) => string.Compare(a.Imya, b.Imya, StringComparison.CurrentCulture));
            WriteLine("После Sort первая модель: " + modeli[0].Imya);

            BaseModel? naydena = modeli.Find(m => m.Imya == "StopFilter");
            if (naydena != null)
            {
                WriteLine("Метод Find нашёл: " + naydena.Imya);
            }

            WriteLine("Min: " + massivOcenok.Min() + ", Max: " + massivOcenok.Max());

            List<SMS> vseSms = rabochiyNabor.Elementy.ToList();
            List<SMS> tolkoSpam = vseSms.Where(s => s.EtoSpam).ToList();
            WriteLine("Where отобрал спам сообщений: " + tolkoSpam.Count + " из " + vseSms.Count);

            vseSms.RemoveAll(s => !s.EtoSpam);
            WriteLine("После RemoveAll осталось спама: " + vseSms.Count);

            bool estKorotkiy = tolkoSpam.Any(s => s.Tekst.Length <= 15);
            WriteLine("Any (есть короткий спам <= 15 символов): " + estKorotkiy);

            var nomeraSpamerov = rabochiyNabor.Elementy
                .Where(s => s.EtoSpam)
                .Select(s => s.Otpravitel);

            Write("Номера спамеров через LINQ (Where + Select): ");
            foreach (string nomer in nomeraSpamerov)
            {
                Write(nomer + " ");
            }
            WriteLine("\n");

            // 3. abstract record + switch (аналог std::variant + std::visit)
            WriteLine("--- 3. Варианты решения (abstract record + switch) ---");
            List<ReshenieFiltra> zhurnalResheniy = new List<ReshenieFiltra>
            {
                new Propusk("+79007654321"),
                new Karantin("Найдено стоп слово"),
                new Blokirovka("+79001112233", new OcenkaSpama(2, 80))
            };

            foreach (ReshenieFiltra reshenie in zhurnalResheniy)
            {
                string opisanie = reshenie switch
                {
                    Propusk p => "  [Пропуск] Сообщение от " + p.Komu + " доставлено",
                    Karantin k => "  [Карантин] Перемещено в спам: " + k.Prichina,
                    Blokirovka b => "  [Блокировка] Номер " + b.Nomer + " заблокирован (риск: " + b.Risk + ")",
                    _ => "  Неизвестное решение"
                };
                WriteLine(opisanie);
            }
            WriteLine();

            // 4. Захват переменной в C# и обобщённый метод
            WriteLine("--- 4. Захват переменной в C# и обобщённый метод ---");
            double porog = 0.50;
            Func<double, bool> proverkaPoroga = p => p >= porog;
            porog = 0.85; // в C# лямбда захватывает саму переменную и видит изменение
            WriteLine("Для p=0,70 после смены porog на 0,85 (лямбда видит 0,85): " + proverkaPoroga(0.70));
            WriteLine("Короткий спам в наборе (захват поля класса): " + rabochiyNabor.PoschitatKorotkiySpam());

            PechatKonteynera("Обобщённый метод (LinkedList)", ocheredProverki);
            PechatKonteynera("Обобщённый метод (OcenkaSpama[])", massivOcenok);
            WriteLine();

            // 5. Делегат Func<double, bool> в поле класса BaseModel
            WriteLine("--- 5. Поведение в свойстве Func<double, bool> ---");
            NaiveBayesModel bayes = new NaiveBayesModel("BayesLambda", rabochiyNabor, 1.0);
            bayes.Obuchit();

            string pismo = "Акция только сегодня!";
            bayes.LyambdaPravilo = p => p >= 0.50;
            WriteLine("Лямбда 1 (порог 0,50) для p=0,70: " + (bayes.ProveritCherezLyambdu(pismo) ? "СПАМ" : "НЕ СПАМ"));

            bayes.LyambdaPravilo = p => p >= 0.85;
            WriteLine("Лямбда 2 (порог 0,85) для p=0,70: " + (bayes.ProveritCherezLyambdu(pismo) ? "СПАМ" : "НЕ СПАМ"));

            WriteLine("\n=== Конец программы ===");
        }
    }
}
