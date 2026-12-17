using System;

namespace SpamDetector
{
    // Значимый тип (struct): оценка риска спама в сотых долях балла
    public readonly struct OcenkaSpama : IEquatable<OcenkaSpama>, IComparable<OcenkaSpama>
    {
        public long Sotye { get; }

        public OcenkaSpama(long bally, int sotye = 0)
        {
            Sotye = bally * 100 + sotye;
        }

        private OcenkaSpama(long tolkoSotye)
        {
            Sotye = tolkoSotye;
        }

        // Арифметические операторы (+ и *)
        public static OcenkaSpama operator +(OcenkaSpama left, OcenkaSpama right)
        {
            return new OcenkaSpama(left.Sotye + right.Sotye);
        }

        public static OcenkaSpama operator *(OcenkaSpama ocenka, int mnozhitel)
        {
            return new OcenkaSpama(ocenka.Sotye * mnozhitel);
        }

        public static OcenkaSpama operator *(int mnozhitel, OcenkaSpama ocenka)
        {
            return ocenka * mnozhitel;
        }

        // Операторы сравнения (в C# перегружаются парами: == / != и < / >)
        public static bool operator ==(OcenkaSpama left, OcenkaSpama right)
        {
            return left.Sotye == right.Sotye;
        }

        public static bool operator !=(OcenkaSpama left, OcenkaSpama right)
        {
            return !(left == right);
        }

        public static bool operator <(OcenkaSpama left, OcenkaSpama right)
        {
            return left.Sotye < right.Sotye;
        }

        public static bool operator >(OcenkaSpama left, OcenkaSpama right)
        {
            return left.Sotye > right.Sotye;
        }

        public bool Equals(OcenkaSpama other)
        {
            return this == other;
        }

        public override bool Equals(object? obj)
        {
            return obj is OcenkaSpama other && Equals(other);
        }

        public override int GetHashCode()
        {
            return Sotye.GetHashCode();
        }

        public int CompareTo(OcenkaSpama other)
        {
            return Sotye.CompareTo(other.Sotye);
        }

        public override string ToString()
        {
            return $"{Sotye / 100},{Sotye % 100:D2} б.";
        }
    }
}
