using System;
using System.Collections.Generic;
using System.Linq;

namespace SpamDetector
{
    public class NaborSMS : IObuchaemaya, IComparable<NaborSMS>
    {
        private string _nazvanie;
        private List<SMS> _elementy;
        private bool _slovarGotov;
        private int _minDlinaSpama;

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

        public List<SMS> Elementy
        {
            get { return _elementy; }
        }

        public NaborSMS()
        {
            _nazvanie = "Основной набор";
            _elementy = new List<SMS>();
            _slovarGotov = false;
            _minDlinaSpama = 25;
        }

        public NaborSMS(string nazvanie)
        {
            _nazvanie = nazvanie;
            _elementy = new List<SMS>();
            _slovarGotov = false;
            _minDlinaSpama = 25;
        }

        public NaborSMS(NaborSMS other)
        {
            _nazvanie = other._nazvanie + " (копия)";
            _elementy = new List<SMS>();
            _slovarGotov = other._slovarGotov;
            _minDlinaSpama = other._minDlinaSpama;
            foreach (SMS sms in other._elementy)
            {
                _elementy.Add(new SMS(sms.Tekst, sms.Otpravitel, sms.EtoSpam));
            }
        }

        // Подсчёт короткого спама с захватом поля экземпляра (_minDlinaSpama)
        public int PoschitatKorotkiySpam()
        {
            return _elementy.Count(sms => sms.EtoSpam && sms.Tekst.Length <= _minDlinaSpama);
        }

        public SMS? NaytiSMS(string otpravitel)
        {
            return _elementy.FirstOrDefault(sms => sms.Otpravitel == otpravitel);
        }

        public SMS? NaytiSMS(int indeks)
        {
            if (indeks >= 0 && indeks < _elementy.Count)
            {
                return _elementy[indeks];
            }
            return null;
        }

        internal string SluzhebnayaSvodka()
        {
            return "[internal] Набор \"" + _nazvanie + "\", записей: " + _elementy.Count;
        }

        public void Obuchit()
        {
            if (_elementy.Count == 0)
            {
                throw new OshibkaObucheniyaException("набор \"" + _nazvanie + "\" пустой");
            }
            _slovarGotov = true;
        }

        public void SbrositObuchenie()
        {
            _slovarGotov = false;
        }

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
            _elementy.Add(new SMS(tekst, otpravitel, etoSpam));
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
