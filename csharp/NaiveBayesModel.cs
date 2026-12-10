using System;

namespace SpamDetector
{
    // Первый наследник: наивный байесовский классификатор
    public class NaiveBayesModel : BaseModel
    {
        private double _sglazhivanie;

        public NaiveBayesModel(string imya, NaborSMS? nabor, double sglazhivanie)
            : base(imya, nabor)
        {
            this._sglazhivanie = sglazhivanie;
            Console.WriteLine("[NaiveBayesModel] Создан классификатор (сглаживание=" + _sglazhivanie + ")");
        }

        // Конструктор копирования (вызывает глубокое копирование базы)
        public NaiveBayesModel(NaiveBayesModel other)
            : base(other)
        {
            this._sglazhivanie = other._sglazhivanie;
            Console.WriteLine("[NaiveBayesModel] Скопирован классификатор");
        }

        public override double VeroyatnostSpama(string tekst)
        {
            if (tekst.Contains("Выиграйте") || tekst.Contains("Скидка"))
            {
                return 0.92;
            }
            return 0.15;
        }

        public override BaseModel Clone()
        {
            return new NaiveBayesModel(this);
        }

        // Переопределение с вызовом base.Opisanie()
        public override string Opisanie()
        {
            return base.Opisanie() + " | тип: NaiveBayes (сглаживание: " + _sglazhivanie + ")";
        }

        // Использование this для передачи текущего объекта во внешний метод
        public void OtpravitVZhurnal()
        {
            Zhurnal.Zapisat(this);
        }
    }

    public static class Zhurnal
    {
        public static void Zapisat(BaseModel model)
        {
            Console.WriteLine("[Журнал моделей] Зарегистрирована: " + model.Opisanie());
        }
    }
}
