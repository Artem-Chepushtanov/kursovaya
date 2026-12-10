using System;
using System.Runtime.CompilerServices;
using System.Text;

namespace SpamDetector
{
    class Program
    {
        // Отдельный метод для создания временного объекта (чтобы в отладке ссылка не удерживалась до конца Main)
        [MethodImpl(MethodImplOptions.NoInlining)]
        static WeakReference<SMS> SozdatVremennoeSMS()
        {
            SMS temp = new SMS("Временное рекламное сообщение", "+79990001122", true);
            return new WeakReference<SMS>(temp);
        }

        static void Main(string[] args)
        {
            Console.OutputEncoding = Encoding.UTF8;
            Console.WriteLine("=== Демонстрация работы классов на C# ===\n");

            // 1. Композиция: NaborSMS создаёт SMS внутри себя
            Console.WriteLine("--- 1. Композиция: NaborSMS содержит SMS ---");
            NaborSMS nabor = new NaborSMS();
            nabor.DobavitSMS("Купите хлеб", "+79001234567", true);
            nabor.DobavitSMS("Привет, как дела?", "+79007654321", false);
            nabor.DobavitSMS("Выиграйте миллион!", "+79001112233", true);
            nabor.Pechat();
            Console.WriteLine("Размер набора: " + nabor.Razmer + "\n");

            // 2. Агрегация: Model использует готовый NaborSMS снаружи
            Console.WriteLine("--- 2. Агрегация: Model использует NaborSMS ---");
            Model model = new Model("NaiveBayes");
            model.Obuchit(nabor);
            Console.WriteLine(model);
            model.Predskazat("Купите сейчас!");
            Console.WriteLine();

            // 3. Проверка правил: пустой набор и необученная модель
            Console.WriteLine("--- 3. Проверка правил: пустой набор ---");
            NaborSMS pustoyNabor = new NaborSMS();
            Model testModel = new Model("TestModel");
            testModel.Obuchit(pustoyNabor);
            testModel.Predskazat("Тест");
            Console.WriteLine();

            // 4. Ссылки (class) и копии (struct)
            Console.WriteLine("--- 4. Ссылки (class) и копии значений (struct) ---");
            SMS pervoe = new SMS("Старый текст", "+79001110000", false);
            SMS vtoroe = pervoe; // копируется ссылка на тот же объект в куче
            vtoroe.Tekst = "Изменённый текст";
            vtoroe.PomititKakSpam();
            Console.WriteLine("Первое SMS: " + pervoe);
            Console.WriteLine("Второе SMS: " + vtoroe);
            Console.WriteLine("Это один и тот же объект: " + (pervoe == vtoroe));

            StatistikaSMS stat1 = new StatistikaSMS();
            stat1.dlinaTeksta = 120;
            stat1.kolichestvoSlov = 15;
            StatistikaSMS stat2 = stat1; // копируется само значение структуры
            stat2.dlinaTeksta = 500;
            Console.WriteLine("Структура 1 (длина): " + stat1.dlinaTeksta);
            Console.WriteLine("Структура 2 (длина): " + stat2.dlinaTeksta + "\n");

            // 5. Освобождение ресурса без деструктора (IDisposable и using)
            Console.WriteLine("--- 5. Освобождение ресурса (IDisposable и using) ---");
            using (ZhurnalProverok zhurnal = new ZhurnalProverok("Сеанс проверки 1"))
            {
                zhurnal.Zapisat("Проверено сообщение от +79001234567");
                zhurnal.Zapisat("Обнаружен спам");
            }
            Console.WriteLine("После выхода из блока using ресурс уже освобождён.\n");

            // 6. Работа сборщика мусора (GC)
            Console.WriteLine("--- 6. Сборщик мусора (WeakReference) ---");
            WeakReference<SMS> nablyudatel = SozdatVremennoeSMS();
            SMS? proverka;
            Console.WriteLine("До сборки мусора объект жив: " + nablyudatel.TryGetTarget(out proverka));

            proverka = null; // убираем локальную ссылку, полученную при проверке
            GC.Collect();
            GC.WaitForPendingFinalizers();

            Console.WriteLine("После GC.Collect() объект жив: " + nablyudatel.TryGetTarget(out proverka));
            Console.WriteLine("\n=== Конец программы ===");

        }
    }
}
