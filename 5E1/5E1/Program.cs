using System.Globalization;

namespace _5E1
{

    internal class Program
    {
        static string GetRelativeTime(DateTime date)
        {
            var now = DateTime.Now.Date;
            var inputDate = date.Date;
            var diff = (now - inputDate).Days;

            if (diff == 0)
            {
                return $"Сегодня, {date:HH:mm}";
            }
            else if (diff == 1)
            {
                return $"Вчера, {date:HH:mm}";
            }
            else if (diff > 1)
            {
                return $"{diff} дней назад, {date:HH:mm}";
            }
            else
            {
                return $"{Math.Abs(diff)} дней в будущем, {date:HH:mm}";
            }
        }

        static void Main(string[] args)
        {
            Console.WriteLine("Введите дату и время в формате dd.MM.yyyy HH:mm");
            string? date;
            date = Console.ReadLine();
            string format = "dd.MM.yyyy HH:mm";

            if (DateTime.TryParseExact(date, format, null, DateTimeStyles.None, out DateTime userDate)) {
                //1 ISO удобный
                string isoFormat = userDate.ToString("yyyy-MM-dd HH:mm");
                Console.WriteLine(isoFormat);

                //2 dd MMMM yyyy года, HH:mm
                string fullFormat = $"{userDate:dd MMMM yyyy года, HH:mm}";
                Console.WriteLine(fullFormat);

                //3 ужас этот....
                string relativeFormat = GetRelativeTime(userDate);
                Console.WriteLine(relativeFormat);
            }

        }
    }
}
