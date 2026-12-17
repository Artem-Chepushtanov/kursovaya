using System;

namespace SpamDetector
{
    // Интерфейс для объектов, поддерживающих обучение
    public interface IObuchaemaya
    {
        void Obuchit();
        void SbrositObuchenie();
        bool Obuchena { get; }
    }

    // Интерфейс стратегии принятия решения о спаме по вероятности
    public interface IPorogStrategiya
    {
        bool EtoSpam(double veroyatnost);
        string NazvanieRezhima { get; }
    }

    // Обычный режим (порог 0.50)
    public class ObychniyPorog : IPorogStrategiya
    {
        public bool EtoSpam(double veroyatnost)
        {
            return veroyatnost >= 0.5;
        }

        public string NazvanieRezhima
        {
            get { return "Обычный (порог 0.50)"; }
        }
    }

    // Строгий режим (порог 0.85)
    public class StrogiyPorog : IPorogStrategiya
    {
        public bool EtoSpam(double veroyatnost)
        {
            return veroyatnost >= 0.85;
        }

        public string NazvanieRezhima
        {
            get { return "Строгий (порог 0.85)"; }
        }
    }

    // Исключение: ошибка обучения (например, пустой набор)
    public class OshibkaObucheniyaException : Exception
    {
        public OshibkaObucheniyaException(string soobshchenie)
            : base("Ошибка обучения: " + soobshchenie)
        {
        }
    }

    // Исключение: попытка проверки текста на необученной модели
    public class ModelNeObuchenaException : Exception
    {
        public ModelNeObuchenaException(string imyaModeli)
            : base("Модель \"" + imyaModeli + "\" ещё не обучена")
        {
        }
    }
}
