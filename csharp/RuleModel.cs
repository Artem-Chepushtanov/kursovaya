using System;

namespace SpamDetector
{
    // Второй наследник: фильтр правил (интерфейс IObuchaemaya НЕ реализует)
    public sealed class RuleModel : BaseModel
    {
        private string _stopSlovo;

        public RuleModel(string imya, NaborSMS? nabor, string stopSlovo)
            : base(imya, nabor)
        {
            _stopSlovo = stopSlovo;
            Console.WriteLine("[RuleModel] Создан фильтр по стоп слову \"" + _stopSlovo + "\"");
        }

        public RuleModel(RuleModel other)
            : base(other)
        {
            _stopSlovo = other._stopSlovo;
        }

        public override double VeroyatnostSpama(string tekst)
        {
            if (tekst.Contains(_stopSlovo))
            {
                return 1.0;
            }
            return 0.0;
        }

        public override bool GotovaKRabote()
        {
            return true;
        }

        public override BaseModel Clone()
        {
            return new RuleModel(this);
        }

        public override string Opisanie()
        {
            return "Фильтр правил -> " + Zagolovok() + " | стоп слово: \"" + _stopSlovo + "\"";
        }
    }
}
