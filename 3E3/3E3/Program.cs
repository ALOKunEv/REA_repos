namespace _3E3
{
    class Rectangle
    {
        public double width { get; init; }
        public double height { get; init; }

        public double Area
        {
            get { return width * height; }
        }
    }
    internal class Program
    {
        static void Main(string[] args)
        {
            Console.WriteLine($"Началося... \n");
            var rec = new Rectangle { width = 10, height = 5 };
            Console.WriteLine($"площадь - {rec.Area}");
        }
    }
}
