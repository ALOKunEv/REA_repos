namespace Var8OkunevMO03
{
    enum Body
    {
        none = 0,
        type1 = 1,
        type2 = 2,
        type3 = 3
    }

    enum Brand
    {
        None = 0,
        Brand1= 1,
        Brand2= 2,
        Brand3= 3
    }

    enum Type
    {
        None = 0,
        Type1 = 1,
        Type2 = 2,
        Type3 = 3
    }

    class Car
    {
        //Пробег авто
        private double _mileage
        {
            get {  return _mileage; } 
            set
            {
                if (value < 0)
                {
                    throw new ArgumentOutOfRangeException(nameof(value), "Некоректно введен данные");
                }
                _mileage = value;
            }
        }

        //Кузов авто 
        private Body _body { get; set; }

        //Тип авто
        private Type _type {  get; set; }


        public Car(double mileage, Body body, Type type)
        {
            _mileage = mileage;
            _body = body;
            _type = type;
        }
    }

    class PassengerCar : Car
    {
        //Вместимость пассажиров
        int _capacity
        {
            get { return _capacity; }
            set
            {
                if (value < 0)
                {
                    throw new ArgumentOutOfRangeException(nameof(value), "Некоректно введен данные");
                }
                _capacity = value;
            }
        }

        public PassengerCar(double mileage, Body body, Type type, int capacity) : base(mileage, body, type)
        {
            _capacity = capacity;
        }

    }

    class Truck : Car
    {
        private double _volume
        {
            get { return _volume; }
            set
            {
                if (value < 0)
                {
                    throw new ArgumentOutOfRangeException(nameof(value), "Некоректно введены данные");
                }
                _volume = value;
            }
        }
        public Truck(double mileage, Body body, Type type) : base(mileage, body, type) { }
    }
    
    internal class Program
    {
        static void Main(string[] args)
        {
              
            Console.WriteLine("Введите количество автомобилей: ");
            int N; 
            N = int.Parse(Console.ReadLine());
            Car[] cars = new Car[N];
            for (int i = 0; i < N; i++)
            {   
                Console.WriteLine("Введите ")
                cars[i] = new Car()
            }
            bool f = true;
            while (f)
            {
                
                
            }
        }
    }
}
