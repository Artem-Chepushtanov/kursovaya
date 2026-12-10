namespace SpamDetector
{
    // Структура для проверки типа значения (struct) из задания
    public struct StatistikaSMS
    {
        public int dlinaTeksta;
        public int kolichestvoSlov;
    }

    // Одно SMS сообщение: текст, отправитель, метка
    public class SMS
    {
        // Поля
        private string _tekst;
        private string _otpravitel;
        private bool _etospam;
        private bool _estmetka;

        // Свойства для доступа к данным
        public string Tekst
        {
            get { return _tekst; }
            set { _tekst = value; }
        }

        public string Otpravitel
        {
            get { return _otpravitel; }
        }

        public bool EtoSpam
        {
            get { return _etospam; }
        }

        public bool EstMetka
        {
            get { return _estmetka; }
        }

        // Конструктор с параметрами
        public SMS(string tekst, string otpravitel, bool etospam)
        {
            _tekst = tekst;
            _otpravitel = otpravitel;
            _etospam = etospam;
            _estmetka = true;
            Console.WriteLine("[SMS] Создано сообщение от " + _otpravitel);
        }

        // Конструктор по умолчанию
        public SMS()
        {
            _tekst = "";
            _otpravitel = "";
            _etospam = false;
            _estmetka = false;
            Console.WriteLine("[SMS] Создано пустое сообщение");
        }

        // Пометить как спам
        public void PomititKakSpam()
        {
            _etospam = true;
            _estmetka = true;
        }

        // Пометить как не спам
        public void PomititKakNeSpam()
        {
            _etospam = false;
            _estmetka = true;
        }

        // Вывод состояния объекта в виде строки
        public override string ToString()
        {
            string metkaText = "не размечено";
            if (_estmetka)
            {
                if (_etospam)
                {
                    metkaText = "спам";
                }
                else
                {
                    metkaText = "не спам";
                }
            }

            return "SMS от " + _otpravitel + ": \"" + _tekst + "\" | метка: " + metkaText;
        }
    }
}
