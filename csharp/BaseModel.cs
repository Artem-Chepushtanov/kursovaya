using System;

namespace SpamDetector
{
    // Абстрактный базовый класс модели обнаружения спама
    public abstract class BaseModel
    {
        private static int _schetchik = 0;
        private int _id;
        private string _imya;
        private bool _obuchena;

        // Защищённое свойство для наследников (снаружи недоступно)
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

        public bool Obuchena
        {
            get { return _obuchena; }
        }

        // Статические методы
        public static int NoviyId()
        {
            _schetchik++;
            return _schetchik;
        }

        public static int VsegoModeley()
        {
            return _schetchik;
        }

        // Конструктор с параметрами
        protected BaseModel(string imya, NaborSMS? nabor)
        {
            _id = NoviyId();
            _imya = imya;
            _obuchena = false;
            Nabor = nabor;
            Console.WriteLine("[BaseModel] Создана база \"" + _imya + "\", ID=" + _id);
        }

        // Конструктор копирования (глубокая копия набора)
        protected BaseModel(BaseModel other)
        {
            _id = NoviyId();
            _imya = other._imya + "_copy";
            _obuchena = other._obuchena;
            if (other.Nabor != null)
            {
                Nabor = new NaborSMS(other.Nabor);
            }
            Console.WriteLine("[BaseModel] Глубокая копия базы \"" + _imya + "\", ID=" + _id);
        }

        // Защищённый вспомогательный метод для наследников
        protected string Zagolovok()
        {
            string nazvanieNabora = (Nabor != null) ? Nabor.Nazvanie : "нет набора";
            return "Модель #" + _id + " [" + _imya + "] (набор: " + nazvanieNabora + ")";
        }

        // Абстрактные методы
        public abstract double VeroyatnostSpama(string tekst);
        public abstract BaseModel Clone();

        // Виртуальный метод с базовой реализацией
        public virtual string Opisanie()
        {
            string status = _obuchena ? "обучена" : "не обучена";
            return Zagolovok() + ", статус: " + status;
        }

        public void Obuchit()
        {
            if (Nabor == null || Nabor.Razmer == 0)
            {
                Console.WriteLine("[BaseModel] ОШИБКА: набор пуст или не задан!");
                return;
            }
            _obuchena = true;
            Console.WriteLine("[BaseModel] \"" + _imya + "\" обучена на " + Nabor.Razmer + " SMS");
        }

        public void PereimenovatNabor(string novoeNazvanie)
        {
            if (Nabor != null)
            {
                Nabor.Nazvanie = novoeNazvanie;
            }
        }

        // Поверхностная копия через MemberwiseClone() (ссылка на Nabor остаётся общей)
        public BaseModel PoverkhnostnayaKopiya()
        {
            BaseModel kopiya = (BaseModel)this.MemberwiseClone();
            kopiya._id = NoviyId();
            kopiya._imya = this._imya + "_shallow";
            return kopiya;
        }
    }
}
