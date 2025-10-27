using System;

// Базовый класс Employee
public class Employee
{
    // Константа с названием компании
    public const string CompanyName = "TechCorp";

    // Статическое readonly поле даты основания компании
    public static readonly DateTime CompanyFoundedDate;

    // Readonly поле ID сотрудника
    public readonly int EmployeeId;

    // Свойства
    public string Name { get; set; }
    public decimal BaseSalary { get; set; }

    // Статический конструктор
    static Employee()
    {
        CompanyFoundedDate = new DateTime(2005, 3, 15);
        Console.WriteLine("Статический конструктор Employee вызван. Компания основана.");
    }

    // Конструктор экземпляра
    public Employee(string name, decimal baseSalary)
    {
        Name = name;
        BaseSalary = baseSalary;
        EmployeeId = new Random().Next(1000, 9999); // Генерация ID
        Console.WriteLine($"Создан сотрудник: {Name}, ID: {EmployeeId}");
    }

    // Виртуальный метод для расчета зарплаты
    public virtual decimal CalculateSalary()
    {
        return BaseSalary;
    }

    // Невиртуальный метод для получения информации о сотруднике
    public string GetEmployeeInfo()
    {
        return $"ID: {EmployeeId}, Имя: {Name}, Зарплата: {CalculateSalary():C}";
    }
}

// Класс Manager, наследующий от Employee
public class Manager : Employee
{
    public decimal Bonus { get; set; }

    public Manager(string name, decimal baseSalary, decimal bonus)
        : base(name, baseSalary)
    {
        Bonus = bonus;
    }

    public override decimal CalculateSalary()
    {
        return BaseSalary + Bonus;
    }
}

// Класс Developer, наследующий от Employee
public class Developer : Employee
{
    public int CompletedProjects { get; set; }

    // Константа премии за проект
    public const decimal ProjectBonus = 500m;

    public Developer(string name, decimal baseSalary, int completedProjects)
        : base(name, baseSalary)
    {
        CompletedProjects = completedProjects;
    }

    public override decimal CalculateSalary()
    {
        return BaseSalary + (CompletedProjects * ProjectBonus);
    }
}

// Главный класс программы
class Program
{
    static void Main(string[] args)
    {
        Console.WriteLine("qwert");

        // Вывод информации о компании
        Console.WriteLine($"Компания: {Employee.CompanyName}");
        Console.WriteLine($"Дата основания: {Employee.CompanyFoundedDate.ToShortDateString()}\n");

        // Создание массива сотрудников
        Employee[] employees = new Employee[]
        {
            new Employee("Иван Иванов", 50000m),
            new Manager("Петр Петров", 70000m, 20000m),
            new Developer("Анна Смирнова", 60000m, 5)
        };

        // Вывод информации о каждом сотруднике 
        foreach (Employee employee in employees)
        {
            Console.WriteLine(employee.GetEmployeeInfo());
            Console.WriteLine($"Метод CalculateSalary вернул: {employee.CalculateSalary():C}\n");

        }
    }
}