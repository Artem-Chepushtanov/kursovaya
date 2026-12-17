using System;

namespace SpamDetector
{
    public abstract class BaseModel
    {
        private static int _schetchik = 0;
        private int _id;
        private string _imya;
        private IPorogStrategiya _strategiya;

        // Поведение в виде делегата Func<double, bool> (аналог std::function в поле)
        public Func<double, bool> LyambdaPravilo { get; set; }

        protected NaborSMS? Nabor { get; set; }

        public int Id
        {
            get { return _id; }
        }

        public string Imya
        {
            get { return _imya; }
            protected set { _imya = value; }
        }

        public static int NoviyId()
        {
            _schetchik++;
            return _schetchik;
        }

        public static int VsegoModeley()
        {
            return _schetchik;
        }

        protected BaseModel(string imya, NaborSMS? nabor)
        {
            _id = NoviyId();
            _imya = imya;
            Nabor = nabor;
            _strategiya = new ObychniyPorog();
            LyambdaPravilo = p => p >= 0.5;
        }

        protected BaseModel(BaseModel other)
        {
            _id = NoviyId();
            _imya = other._imya + "_copy";
            _strategiya = new ObychniyPorog();
            LyambdaPravilo = other.LyambdaPravilo;
            if (other.Nabor != null)
            {
                Nabor = new NaborSMS(other.Nabor);
            }
        }

        protected string Zagolovok()
        {
            string nazvanieNabora = (Nabor != null) ? Nabor.Nazvanie : "нет набора";
            return "Модель #" + _id + " [" + _imya + "] (набор: " + nazvanieNabora + ")";
        }

        public abstract double VeroyatnostSpama(string tekst);
        public abstract bool GotovaKRabote();
        public abstract BaseModel Clone();

        public virtual string Opisanie()
        {
            return Zagolovok() + ", режим: " + _strategiya.NazvanieRezhima;
        }

        public string Kategoriya()
        {
            return "Базовая модель обнаружения спама";
        }

        public void SetStrategiya(IPorogStrategiya novayaStrategiya)
        {
            _strategiya = novayaStrategiya;
        }

        public bool ProveritTekst(string tekst)
        {
            if (!GotovaKRabote())
            {
                throw new ModelNeObuchenaException(_imya);
            }
            double p = VeroyatnostSpama(tekst);
            return _strategiya.EtoSpam(p);
        }

        public bool ProveritCherezLyambdu(string tekst)
        {
            if (!GotovaKRabote())
            {
                throw new ModelNeObuchenaException(_imya);
            }
            double p = VeroyatnostSpama(tekst);
            return LyambdaPravilo(p);
        }

        public void PereimenovatNabor(string novoeNazvanie)
        {
            if (Nabor != null)
            {
                Nabor.Nazvanie = novoeNazvanie;
            }
        }
    }
}
