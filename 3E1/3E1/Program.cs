using System;
using System.Security.AccessControl;
namespace _3E1
{
    class BankAccount
    {
        private int _balance = 0;

        public int Balance
        {
            get { return _balance;}
        }

        public void Deposit(int amount)
        {
            if (amount > 0)
            {
                _balance = amount;
                Console.WriteLine($"Баланс был пополнен на {amount}");
                Console.WriteLine($"Текущий баланс - {_balance}");


            }
            else
            {
                Console.WriteLine("Невменяемая сумма пополнения" );
            }
        }

        public void Withdraw(int amount)
        {
            if ((amount > 0) && (_balance - amount >=0))
            {
                _balance -= amount;
                Console.WriteLine($"С балансо было снято {amount}");
                Console.WriteLine($"Текущий баланс - {_balance}");

            }
            else
            {
                Console.WriteLine("Невменяемая сумма пополнения");
            }


        }
    }
    internal class Program
    {
        static void Main(string[] args)
        {
            Console.WriteLine("Начало работы программы..");
            BankAccount ac1 = new BankAccount();

            Console.WriteLine($"Текущий баланс - {ac1.Balance}");
            ac1.Deposit(1500);
            ac1.Withdraw(500);

        }
    }
}
