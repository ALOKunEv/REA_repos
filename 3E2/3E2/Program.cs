namespace _3E2
{
    class User
    {
        public string Email { get; set; }

        private int _age;

        public int Age
        {
            get { return _age; }
            set
            {
                if (value > 150 || value < 0)
                    throw new ArgumentException("Недопустимый возраст");

                _age = value;
            }
        }
    }

    internal class Program
    {
        static void Main(string[] args)
        {
            Console.WriteLine($"Начало работы программы \n");
            var Sasha = new User();
            Sasha.Email = "okunev.alexandr@yandex.com";
            Sasha.Age = 20;
            Console.WriteLine($"У саши почта такая - {Sasha.Email}\n А возраст - {Sasha.Age}");

        }
    }
}
