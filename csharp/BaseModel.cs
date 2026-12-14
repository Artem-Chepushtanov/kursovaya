using System;

namespace SpamDetector
{
    // Абстрактный базовый класс модели обнаружения спама
    public abstract class BaseModel
    {
        private static int _schetchik = 0;
        private int _id;
        private string _imya;
        private IPorogStrategiya _strategiya;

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
            Console.WriteLine("[BaseModel] Создана база \"" + _imya + "\", ID=" + _id);
        }

        protected BaseModel(BaseModel other)
        {
            _id = NoviyId();
            _imya = other._imya + "_copy";
            _strategiya = new ObychniyPorog();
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

        // Абстрактные методы
        public abstract double VeroyatnostSpama(string tekst);
        public abstract bool GotovaKRabote();
        public abstract BaseModel Clone();

        // Виртуальный метод (позднее связывание)
        public virtual string Opisanie()
        {
            return Zagolovok() + ", режим: " + _strategiya.NazvanieRezhima;
        }

        // Обычный метод без virtual (раннее связывание)
        public string Kategoriya()
        {
            return "Базовая модель обнаружения спама";
        }

        // Динамическая смена стратегии порога
        public void SetStrategiya(IPorogStrategiya novayaStrategiya)
        {
            _strategiya = novayaStrategiya;
            Console.WriteLine("[BaseModel] Для \"" + _imya + "\" установлен режим: " + _strategiya.NazvanieRezhima);
        }

        // Итоговая проверка текста (выбрасывает исключение, если модель не обучена)
        public bool ProveritTekst(string tekst)
        {
            if (!GotovaKRabote())
            {
                throw new ModelNeObuchenaException(_imya);
            }
            double p = VeroyatnostSpama(tekst);
            return _strategiya.EtoSpam(p);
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
