namespace SpamDetector
{
    // Модель (агрегация: использует готовый NaborSMS, переданный снаружи)
    public class Model
    {
        private string _imya;
        private bool _obuchena;
        private int _obuchenaNa;

        // Свойства
        public string Imya
        {
            get { return _imya; }
        }

        public bool Obuchena
        {
            get { return _obuchena; }
        }

        public int ObuchenaNa
        {
            get { return _obuchenaNa; }
        }

        // Конструктор с параметрами
        public Model(string imya)
        {
            _imya = imya;
            _obuchena = false;
            _obuchenaNa = 0;
            Console.WriteLine("[Model] Создана модель \"" + _imya + "\"");
        }

        // Обучить модель на наборе
        public void Obuchit(NaborSMS nabor)
        {
            if (nabor.Razmer == 0)
            {
                Console.WriteLine("[Model] ОШИБКА: нельзя обучить модель на пустом наборе!");
                return;
            }

            _obuchena = true;
            _obuchenaNa = nabor.Razmer;
            Console.WriteLine("[Model] Модель \"" + _imya + "\" обучена на " + _obuchenaNa + " SMS");
        }

        // Предсказать для текста
        public void Predskazat(string tekst)
        {
            if (!_obuchena)
            {
                Console.WriteLine("[Model] ОШИБКА: модель не обучена! Сначала обучите.");
                return;
            }

            Console.WriteLine("[Model] Предсказание для \"" + tekst + "\": (заглушка)");
        }

        public override string ToString()
        {
            string status = _obuchena ? "обучена" : "не обучена";
            return "Модель \"" + _imya + "\": " + status + ", обучена на " + _obuchenaNa + " SMS";
        }
    }
}
