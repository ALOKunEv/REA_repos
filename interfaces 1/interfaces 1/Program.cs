namespace interfaces_1
{
    internal class Program
    {
        class Animal : IComparable<Animal>
        {
            //Свойства класса Animal
            public int Age { get; set; }
            public string Name { get; set; }

            //Конструктор класса 
            public Animal(int _age, string _name)
            {
                Age = _age;
                Name = _name;
            }
            
            public int CompareTo(Animal other) //Как я это сделал???????????
            {
                if (other == null) { return 0; }
                //Сравниваем по возрасту
                return Age.CompareTo(other.Age);
            }

            class AnimalComparerByAge : IComparer<Animal> 
            {
                public int Compare(Animal x, Animal y)
                {
                    if (x.Age < y.Age) { return -1; }
                    else if (x.Age > y.Age) { return 1; }
                    else { return 0; }

                }
            }
        }
        static void Main(string[] args)
        {
            List<Animal> list = new List<Animal>
            {
                new Animal(2, "Dog"),
                new Animal(3, "Cat"),
                new Animal(50, "Parrot"),
                new Animal(1, "Fish")
            };

            foreach (var item in list)
            {
                System.Console.WriteLine(item.Name + " " + item.Age);
            }

            list.Sort();
            foreach (var item in list)
            {
                System.Console.WriteLine(item.Name + " " + item.Age);
            }


        }
    }
}
