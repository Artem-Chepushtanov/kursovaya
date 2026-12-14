using System;
using System.Collections.Generic;

namespace SpamDetector
{
    // Набор SMS: реализует IObuchaemaya и стандартный интерфейс IComparable<NaborSMS>
    public class NaborSMS : IObuchaemaya, IComparable<NaborSMS>
    {
        private string _nazvanie;
        private List<SMS> _elementy;
        private bool _slovarGotov;

        public string Nazvanie
        {
            get { return _nazvanie; }
            set { _nazvanie = value; }
        }

        public int Razmer
        {
            get { return _elementy.Count; }
        }

        public bool Obuchena
        {
            get { return _slovarGotov; }
        }

        public NaborSMS()
        {
            _nazvanie = "Основной набор";
            _elementy = new List<SMS>();
            _slovarGotov = false;
        }

        public NaborSMS(string nazvanie)
        {
            _nazvanie = nazvanie;
            _elementy = new List<SMS>();
            _slovarGotov = false;
        }

        public NaborSMS(NaborSMS other)
        {
            _nazvanie = other._nazvanie + " (копия)";
            _elementy = new List<SMS>();
            _slovarGotov = other._slovarGotov;
            foreach (SMS sms in other._elementy)
            {
                _elementy.Add(new SMS(sms.Tekst, sms.Otpravitel, sms.EtoSpam));
            }
        }

        // Реализация IObuchaemaya
        public void Obuchit()
        {
            if (_elementy.Count == 0)
            {
                throw new OshibkaObucheniyaException("набор \"" + _nazvanie + "\" пустой");
            }
            _slovarGotov = true;
            Console.WriteLine("[NaborSMS] Словарь признаков набора \"" + _nazvanie + "\" подготовлен (" + _elementy.Count + " SMS)");
        }

        public void SbrositObuchenie()
        {
            _slovarGotov = false;
        }

        // Реализация стандартного интерфейса IComparable<NaborSMS> (сортировка по размеру набора)
        public int CompareTo(NaborSMS? other)
        {
            if (other == null)
            {
                return 1;
            }
            return _elementy.Count.CompareTo(other._elementy.Count);
        }

        public void DobavitSMS(string tekst, string otpravitel, bool etoSpam)
        {
            SMS novoeSms = new SMS(tekst, otpravitel, etoSpam);
            _elementy.Add(novoeSms);
        }

        public void Pechat()
        {
            Console.WriteLine("Набор \"" + _nazvanie + "\" (" + _elementy.Count + " шт.):");
            foreach (SMS sms in _elementy)
            {
                Console.WriteLine(sms);
            }
        }
    }
}
