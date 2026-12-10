using System;

namespace SpamDetector
{
    // Одно SMS сообщение: текст, отправитель, метка
    public class SMS
    {
        private string _tekst;
        private string _otpravitel;
        private bool _etospam;
        private bool _estmetka;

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

        public SMS(string tekst, string otpravitel, bool etospam)
        {
            _tekst = tekst;
            _otpravitel = otpravitel;
            _etospam = etospam;
            _estmetka = true;
        }

        public SMS()
        {
            _tekst = "";
            _otpravitel = "";
            _etospam = false;
            _estmetka = false;
        }

        public void PomititKakSpam()
        {
            _etospam = true;
            _estmetka = true;
        }

        public void PomititKakNeSpam()
        {
            _etospam = false;
            _estmetka = true;
        }

        // Сравнение двух SMS по содержимому (текст и отправитель)
        public override bool Equals(object? obj)
        {
            if (ReferenceEquals(this, obj))
            {
                return true;
            }
            if (obj is SMS drugoe)
            {
                return _tekst == drugoe._tekst && _otpravitel == drugoe._otpravitel;
            }
            return false;
        }

        public override int GetHashCode()
        {
            return HashCode.Combine(_tekst, _otpravitel);
        }

        public override string ToString()
        {
            string metkaText = "не размечено";
            if (_estmetka)
            {
                metkaText = _etospam ? "спам" : "не спам";
            }
            return "SMS от " + _otpravitel + ": \"" + _tekst + "\" | метка: " + metkaText;
        }
    }
}
