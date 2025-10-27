namespace EX2t2
{
    class SmartNumber
    {
        public double _value;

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

        public override int GetHashCode()
        {
            return base.GetHashCode();
        }

        public override bool Equals(object? obj)
        {
            return base.Equals(obj);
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

        public static explicit operator string(SmartNumber val)
        {
            return (string)val._value.ToString();
        }


        //Неявное преобразование из SmartNumber в string

        //Переопределить методы ToString, Equals и GetHashCode

    }
    internal class Program
    {
        static void Main(string[] args)
        {
            // Неявное преобразование в SmartNumber
            Console.WriteLine("Неявное преобразование в SmartNumber");
            SmartNumber num1 = 1;
            SmartNumber num2 = 2.3;
            Console.WriteLine($"num1: {num1.GetType()}\nnum2: {num2.GetType()}");

            //Арифметические операции
            SmartNumber num3 = num1 + num2;
            Console.WriteLine($"num1+num2 = {num3._value}");

            //Явные преобразования в int и double
            Console.WriteLine($"Явные преобразования в int и double");
            int num4;
            double num5;
            num4 = (int)num1;
            num5 = (double)num2;
            Console.WriteLine($"num4: {num4.GetType()}\nnum5: {num5.GetType()}");




        }
    }
}
