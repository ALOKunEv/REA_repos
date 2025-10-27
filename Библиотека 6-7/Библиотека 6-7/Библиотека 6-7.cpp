#include <iostream>
#include <vector>
#include <string>
#include <ctime>
#include <iomanip>

using namespace std;

// Структура для хранения информации о читателе
struct Reader {
    string name;      // Имя читателя
    time_t issueDate; // Дата выдачи книги
};

// Класс Book
class Book {
public:
    string title;       // Название книги
    vector<string> authors; // Авторы
    unsigned int year;  // Год издания
    string publisher;   // Издательство
    unsigned int pages; // Количество страниц

    // Конструктор для инициализации книги
    Book(string t, vector<string> a, unsigned int y, string p, unsigned int pg)
        : title(t), authors(a), year(y), publisher(p), pages(pg) {}

    // Метод для вывода информации о книге
    virtual void printBookInfo() const {
        cout << "Title: " << title << endl;
        cout << "Authors: ";
        for (vector<string>::const_iterator it = authors.begin(); it != authors.end(); ++it) {
            cout << *it << " ";
        }
        cout << endl;
        cout << "Year: " << year << endl;
        cout << "Publisher: " << publisher << endl;
        cout << "Pages: " << pages << endl;
    }
};

// Класс CatalogBook, наследующий от Book
class CatalogBook : public Book {
public:
    unsigned int id;          // Идентификатор книги в каталоге
    unsigned int quantity;    // Общее количество экземпляров
    unsigned int instances;   // Количество экземпляров в наличии
    vector<Reader> picked;    // Список читателей и дата выдачи книги

    // Конструктор для инициализации книги в каталоге
    CatalogBook(string t, vector<string> a, unsigned int y, string p, unsigned int pg, unsigned int q, unsigned int id)
        : Book(t, a, y, p, pg), quantity(q), instances(q), id(id) {}

    // Метод для вывода информации о книге и читателях
    void printCatalogBookInfo() const {
        printBookInfo();
        cout << "Catalog ID: " << id << endl;
        cout << "Total copies: " << quantity << endl;
        cout << "Available copies: " << instances << endl;

        if (picked.empty()) {
            cout << "No readers picked this book yet." << endl;
        }
        else {
            cout << "Readers who picked the book: " << endl;
            for (vector<Reader>::const_iterator it = picked.begin(); it != picked.end(); ++it) {
                char dateBuffer[80];
                struct tm* tm_info = localtime(&it->issueDate);
                strftime(dateBuffer, 80, "%Y-%m-%d", tm_info);
                cout << "Reader: " << it->name << ", Issue Date: " << dateBuffer << endl;
            }
        }
    }

    // Метод для добавления читателя
    void addReader(const string& readerName) {
        if (instances > 0) {
            Reader reader = { readerName, time(0) };
            picked.push_back(reader);
            instances--;
            cout << "Book issued to " << readerName << endl;
        }
        else {
            cout << "No copies available for issuing!" << endl;
        }
    }

    // Метод для возврата книги
    void returnBook(const string& readerName) {
        for (vector<Reader>::iterator it = picked.begin(); it != picked.end(); ++it) {
            if (it->name == readerName) {
                picked.erase(it);
                instances++;
                cout << "Book returned by " << readerName << endl;
                return;
            }
        }
        cout << "Reader " << readerName << " did not borrow this book." << endl;
    }
// Метод для поиска читателей, не вернувших книгу в течение года
    void findReadersNotReturned() const {
        time_t currentTime = time(0);
        struct tm* currentTm = localtime(&currentTime);
        currentTm->tm_year -= 1;  // Вычисляем дату год назад
        time_t yearAgo = mktime(currentTm);
        bool found = false;
        for (vector<Reader>::const_iterator it = picked.begin(); it != picked.end(); ++it) {
            if (it->issueDate < yearAgo) {
                char dateBuffer[80];
                struct tm* tm_info = localtime(&it->issueDate);
                strftime(dateBuffer, 80, "%Y-%m-%d", tm_info);
                cout << "Reader: " << it->name << ", Issue Date: " << dateBuffer << endl;
                found = true;
            }
        }

        if (!found) {
            cout << "All books have been returned on time." << endl;
        }
    }
};

// Класс для работы с библиотечным каталогом
class LibraryCatalog {
private:
    vector<CatalogBook> catalogBooks;

public:
    // Метод для добавления книги в каталог
    void addBookToCatalog(const CatalogBook& book) {
        catalogBooks.push_back(book);
        cout << "Book added to the catalog." << endl;
    }

    // Метод для удаления книги из каталога по ID
    void removeBookFromCatalog(unsigned int id) {
        for (vector<CatalogBook>::iterator it = catalogBooks.begin(); it != catalogBooks.end(); ++it) {
            if (it->id == id) {
                catalogBooks.erase(it);
                cout << "Book removed from the catalog." << endl;
                return;
            }
        }
        cout << "Book with ID " << id << " not found." << endl;
    }

    // Метод для поиска книги по названию или автору
    void searchBook(const string& query) const {
        bool found = false;
        for (vector<CatalogBook>::const_iterator it = catalogBooks.begin(); it != catalogBooks.end(); ++it) {
            if (it->title == query) {
                cout << "Found book by title:" << endl;
                it->printCatalogBookInfo();
                found = true;
            }
            for (vector<string>::const_iterator authorIt = it->authors.begin(); authorIt != it->authors.end(); ++authorIt) {
                if (*authorIt == query) {
                    cout << "Found book by author:" << endl;
                    it->printCatalogBookInfo();
                    found = true;
                    break;
                }
            }
        }

        if (!found) {
            cout << "No books found for the search query." << endl;
        }
    }

    // Метод для вывода информации о всех книгах в каталоге
    void printAllBooks() const {
        if (catalogBooks.empty()) {
            cout << "No books in the catalog." << endl;
            return;
        }
        for (vector<CatalogBook>::const_iterator it = catalogBooks.begin(); it != catalogBooks.end(); ++it) {
            it->printCatalogBookInfo();
            cout << endl;
        }
    }
};

// Главная функция с меню
int main() {
    LibraryCatalog catalog;
    int choice;

    while (true) {
        cout << "Library Catalog Menu:" << endl;
        cout << "1. Add a new book to the catalog" << endl;
        cout << "2. Remove a book from the catalog" << endl;
        cout << "3. Search for a book by title or author" << endl;
        cout << "4. Issue a book to a reader" << endl;
        cout << "5. Return a book" << endl;
        cout << "6. Find readers who haven't returned the book in a year" << endl;
        cout << "7. Display all books in the catalog" << endl;
        cout << "8. Exit" << endl;  // Добавляем пункт для выхода
        cout << "Choose an option (1-8): ";
        cin >> choice;

        if (choice == 8) {
            cout << "Exiting program." << endl;
            break; // Выход из программы
        }
        // Вставьте код обработки каждого выбора меню здесь
        switch (choice) {
        case 1: {
            // Добавление книги в каталог
            string title, publisher;
            unsigned int year, pages, quantity, id;
            int authorCount;

            cout << "Enter book title: ";
            cin.ignore();
            getline(cin, title);

            cout << "Enter number of authors: ";
            cin >> authorCount;
            vector<string> authors(authorCount);
            cout << "Enter authors' names:" << endl;
            for (int i = 0; i < authorCount; ++i) {
                cout << "Author " << i + 1 << ": ";
                cin.ignore();
                getline(cin, authors[i]);
            }

            cout << "Enter year of publication: ";
            cin >> year;

            cout << "Enter publisher: ";
            cin.ignore();
            getline(cin, publisher);

            cout << "Enter number of pages: ";
            cin >> pages;

            cout << "Enter quantity of books: ";
            cin >> quantity;

            cout << "Enter book ID: ";
            cin >> id;

            CatalogBook newBook(title, authors, year, publisher, pages, quantity, id);
        }
        }
    }
}