namespace _4E1
{
    enum OrderStatus
    {
        New = 0,
        Processing = 1,
        Shipped = 2,
        Delivered =3,
        Cancelled = 4
    }

    class Order
    {
        private int _id { get; set; }
        private string _ProductName { get; set; }
        private OrderStatus _Status { get; set; }
        public Order(int id, string name, OrderStatus status) {
            _id = id;
            _ProductName = name;
            _Status = status;
        }

        public void DisplayOrderInfo()
        {
            Console.WriteLine($" id - {_id}\n name - {_ProductName}\n status - {_Status}\n");
        }

        public bool CanCancelOrder()
        {
            if (_Status == OrderStatus.New || _Status == OrderStatus.Processing) {  return true; } else { return false; }
        }
    }

    internal class Program
    {
        static void Main(string[] args)
        {
            Order or1 = new Order(101, "Ноутбук", OrderStatus.Cancelled );
            or1.DisplayOrderInfo();

            if (or1.CanCancelOrder()) { Console.WriteLine("Можно отменить)))"); } else { Console.WriteLine("нет"); }
            Console.WriteLine("Hello, World!");

            switch 
        }
    }
}
