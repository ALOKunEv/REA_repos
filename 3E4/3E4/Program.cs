namespace _3E4
{
    class SimpleIntArray
    {
        private int[] _array = new int[4];
        public int[] Array
        {
            set
            {
                _array = value;
            }

        }


    }

    internal class Program
    {
        static void Main(string[] args)
        {
            Console.WriteLine("Hello, World!");
        }
    }
}
