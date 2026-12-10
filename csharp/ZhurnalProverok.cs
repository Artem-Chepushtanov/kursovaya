using System;

namespace SpamDetector
{
    // Вспомогательный класс для демонстрации освобождения ресурса через IDisposable
    public class ZhurnalProverok : IDisposable
    {
        private string _nazvanie;

        public ZhurnalProverok(string nazvanie)
        {
            _nazvanie = nazvanie;
            Console.WriteLine("[+] Журнал проверок открыт: " + _nazvanie);
        }

        public void Zapisat(string stroka)
        {
            Console.WriteLine("    Запись в журнал: " + stroka);
        }

        // Вызывается автоматически при выходе из блока using
        public void Dispose()
        {
            Console.WriteLine("[-] Журнал проверок закрыт (ресурс освобождён): " + _nazvanie);
        }
    }
}
