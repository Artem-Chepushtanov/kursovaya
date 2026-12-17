using System;
using System.Collections.Generic;
using System.Linq;

namespace SpamDetector
{
    // Обобщённый класс с ограничением where T : BaseModel
    public class KatalogModeley<T> where T : BaseModel
    {
        private string _nazvanie;
        private List<T> _elementy;

        public string Nazvanie
        {
            get { return _nazvanie; }
        }

        public int Razmer
        {
            get { return _elementy.Count; }
        }

        public KatalogModeley(string nazvanie)
        {
            _nazvanie = nazvanie;
            _elementy = new List<T>();
        }

        // Обычные (необобщённые) методы
        public void Dobavit(T model)
        {
            _elementy.Add(model);
        }

        public T this[int indeks]
        {
            get { return _elementy[indeks]; }
        }

        public List<T> OsvoboditVse()
        {
            List<T> kopiya = new List<T>(_elementy);
            _elementy.Clear();
            return kopiya;
        }

        // Обобщённый метод со своим параметром типа U (where U : T)
        public void PerenestiIz<U>(KatalogModeley<U> drugoy) where U : T
        {
            _elementy.AddRange(drugoy.OsvoboditVse().Cast<T>());
        }
    }
}
