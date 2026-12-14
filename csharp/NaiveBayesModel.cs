using System;

namespace SpamDetector
{
    // Множественное наследование: класс BaseModel + интерфейс IObuchaemaya
    public class NaiveBayesModel : BaseModel, IObuchaemaya
    {
        private double _sglazhivanie;
        private bool _obuchena;

        public bool Obuchena
        {
            get { return _obuchena; }
        }

        public NaiveBayesModel(string imya, NaborSMS? nabor, double sglazhivanie)
            : base(imya, nabor)
        {
            _sglazhivanie = sglazhivanie;
            _obuchena = false;
            Console.WriteLine("[NaiveBayesModel] Создан классификатор (сглаживание=" + _sglazhivanie + ")");
        }

        public NaiveBayesModel(NaiveBayesModel other)
            : base(other)
        {
            _sglazhivanie = other._sglazhivanie;
            _obuchena = other._obuchena;
        }

        public void Obuchit()
        {
            if (Nabor == null || Nabor.Razmer == 0)
            {
                throw new OshibkaObucheniyaException("нельзя обучить модель \"" + Imya + "\" на пустом наборе");
            }
            _obuchena = true;
            Console.WriteLine("[NaiveBayesModel] \"" + Imya + "\" обучена на " + Nabor.Razmer + " SMS");
        }

        public void SbrositObuchenie()
        {
            _obuchena = false;
            Console.WriteLine("[NaiveBayesModel] Обучение модели \"" + Imya + "\" сброшено");
        }

        public override double VeroyatnostSpama(string tekst)
        {
            if (tekst.Contains("Выиграйте"))
            {
                return 0.95;
            }
            if (tekst.Contains("Акция"))
            {
                return 0.70;
            }
            return 0.15;
        }

        public override bool GotovaKRabote()
        {
            return _obuchena;
        }

        public override BaseModel Clone()
        {
            return new NaiveBayesModel(this);
        }

        // Позднее связывание (override)
        public override string Opisanie()
        {
            string status = _obuchena ? "обучена" : "не обучена";
            return base.Opisanie() + " | статус: " + status + " | тип: NaiveBayes";
        }

        // Раннее связывание (скрытие метода базы с помощью слова new)
        public new string Kategoriya()
        {
            return "Вероятностный классификатор (NaiveBayes)";
        }
    }
}
