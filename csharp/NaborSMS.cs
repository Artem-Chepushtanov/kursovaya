using System.Collections.Generic;

namespace SpamDetector
{
    // Набор SMS (композиция: сам создаёт объекты SMS и хранит их внутри)
    public class NaborSMS
    {
        private List<SMS> _elementy;

        // Свойство: сколько SMS в наборе
        public int Razmer
        {
            get { return _elementy.Count; }
        }

        // Конструктор по умолчанию (создаёт пустой набор)
        public NaborSMS()
        {
            _elementy = new List<SMS>();
            Console.WriteLine("[NaborSMS] Создан пустой набор");
        }

        // Добавить SMS в набор (создаётся внутри, наружу не отдаётся)
        public void DobavitSMS(string tekst, string otpravitel, bool etoSpam)
        {
            SMS novoeSms = new SMS(tekst, otpravitel, etoSpam);
            _elementy.Add(novoeSms);
        }

        // Вывести все SMS
        public void Pechat()
        {
            Console.WriteLine("Набор SMS (" + _elementy.Count + " шт.):");
            foreach (SMS sms in _elementy)
            {
                Console.WriteLine(sms);
            }
        }

        public override string ToString()
        {
            return "Набор SMS (количество: " + _elementy.Count + ")";
        }
    }
}
