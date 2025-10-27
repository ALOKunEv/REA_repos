using System.ComponentModel.Design;

namespace _4E2
{
    [Flags]
    enum UserPermission
    {
        None = 0,
        Read = 1,
        Write = 2,
        Delete = 4,
        Execute = 8,
        ReadWrite = Read | Write, //  10
        ReadWriteDelete = ReadWrite | Delete
    }

    class User
    {
        private string _name { get; set; }
        private UserPermission _permission { get; set; }
        public User(string name, UserPermission permission)
        {
            _name = name;
            _permission = permission;
        }
        public void HasPermission(UserPermission permission) 
        {
            if (_permission.HasFlag(permission)) { Console.WriteLine($"У пользователя есть доступ {permission}"); } else { Console.WriteLine("у пользователя нет данного права"); }
        }

        public void AddPermission(UserPermission permission) {
            _permission = _permission | permission;
        }
        public void RemovePermission(UserPermission permission) { _permission &= ~permission; }

    }

    internal class Program
    {
        static void Main(string[] args)
        {
            User u1 = new User("U1", UserPermission.Read);
            User u2 = new User("U2", UserPermission.Delete);
            User u3 = new User("U3", UserPermission.Write);

            u1.HasPermission(UserPermission.Read);
            u1.AddPermission(UserPermission.Delete);

            u2.HasPermission(UserPermission.Write);
            u2.AddPermission(UserPermission.Read);
            u2.RemovePermission(UserPermission.Read);
            u2.AddPermission(UserPermission.Delete);

        }
    }
}
