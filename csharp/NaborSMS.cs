using System;
using System.Collections.Generic;

namespace SpamDetector
{
    // Набор SMS (композиция: содержит SMS внутри себя)
    public class NaborSMS
    {
        private string _nazvanie;
        private List<SMS> _elementy;

        public string Nazvanie
        {
            get { return _nazvanie; }
            set { _nazvanie = value; }
        }

        public int Razmer
        {
            get { return _elementy.Count; }
        }

        public NaborSMS()
        {
            _nazvanie = "Основной набор";
            _elementy = new List<SMS>();
        }

        public NaborSMS(string nazvanie)
        {
            _nazvanie = nazvanie;
            _elementy = new List<SMS>();
        }

        // Конструктор копирования набора (для глубокой копии модели)
        public NaborSMS(NaborSMS other)
        {
            _nazvanie = other._nazvanie + " (копия)";
            _elementy = new List<SMS>();
            foreach (SMS sms in other._elementy)
            {
                _elementy.Add(new SMS(sms.Tekst, sms.Otpravitel, sms.EtoSpam));
            }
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
