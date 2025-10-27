using System;


namespace EX2
{
    public class SmartNumber()
    {
        private double _value;

        //Конструктор
        
        public SmartNumber(double val)
        {
            _value = val;
        }
        
        //Перегрузка операторов
        public static double operator +(SmartNumber leftOp, SmartNumber rightOp) => leftOp._value + rightOp._value;
        public static double operator -(SmartNumber leftOp, SmartNumber rightOp) => leftOp._value - rightOp._value;
        public static double operator *(SmartNumber leftOp, SmartNumber rightOp) => leftOp._value * rightOp._value;
        public static bool operator ==(SmartNumber leftOp, SmartNumber rightOp)
        {
            if (leftOp == rightOp)
            {
                return true;
            }
            else
            {
                return false;
            }
        }
        public static bool operator !=(SmartNumber leftOp, SmartNumber rightOp)
        {
            if (leftOp == rightOp)
            {
                return false;
            }
            else
            {
                return true;
            }
        }

        //Неявное преобразование
        public static implicit operator SmartNumber(int val)
        {
            return new SmartNumber(val);
        }

        public static implicit operator SmartNumber(double val)
        {
            return new SmartNumber(val);
        }
        
        //Явные преобразования
        public static explicit operator int(SmartNumber val) => (int)val._value;

        public static explicit operator double(SmartNumber val) => (double)val._value;

        public static explicit operator decimal(SmartNumber val) => (decimal)val._value;

        public static explicit operator string(SmartNumber val) {
            return (string)val._value.ToString();
        }
        

        //Неявное преобразование из SmartNumber в string

        //Переопределить методы ToString, Equals и GetHashCode


    }
    internal class Program
    {
        static void Main(string[] args)
        {
            Console.WriteLine("Hello, World!");
        }
    }
}
