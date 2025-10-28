#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

// Класс Book остается практически без изменений
class Book {
private:
    std::string title;
    std::string author;
    bool isAvailable;

public:
    Book(const std::string& t, const std::string& a)
        : title(t), author(a), isAvailable(true) {
    }

    // Геттеры
    std::string getTitle() const { return title; }
    std::string getAuthor() const { return author; }
    bool getIsAvailable() const { return isAvailable; }

    // Сеттер для isAvailable
    void setIsAvailable(bool available) { isAvailable = available; }
};

// Предварительное объявление класса User для использования в Library
class User;

class Library {
private:
    std::vector<Book> books;

public:
    // Добавление книги в библиотеку
    void addBook(const Book& book) {
        books.push_back(book);
        std::cout << "Книга \"" << book.getTitle() << "\" добавлена в библиотеку.\n";
    }

    // Удаление книги по названию
    void removeBook(const std::string& title) {
        auto it = std::find_if(books.begin(), books.end(),
            [&title](const Book& book) {
                return book.getTitle() == title;
            });
        if (it != books.end()) {
            books.erase(it);
            std::cout << "Книга \"" << title << "\" удалена из библиотеки.\n";
        }
        else {
            std::cout << "Книга \"" << title << "\" не найдена в библиотеке.\n";
        }
    }

    // Поиск книги по названию (возвращает указатель для модификации состояния)
    Book* findBook(const std::string& title) {
        for (auto& book : books) {
            if (book.getTitle() == title) {
                return &book;
            }
        }
        return nullptr;
    }

    // Отображение всех книг
    void displayBooks() const {
        if (books.empty()) {
            std::cout << "В библиотеке пока нет книг.\n";
            return;
        }
        std::cout << "Список книг в библиотеке:\n";
        for (const auto& book : books) {
            std::cout << " - \"" << book.getTitle()
                << "\" by " << book.getAuthor()
                << " [" << (book.getIsAvailable() ? "Доступна" : "Выдана")
                << "]\n";
        }
    }

    // Основной метод для взятия книги (вызывается из User::takeBook)
    bool borrowBook(User& user, const std::string& title);

    // Основной метод для возврата книги (вызывается из User::giveBackBook)
    bool returnBook(User& user, const std::string& title);
};

// Класс User
class User {
private:
    std::string name;
    std::vector<std::string> borrowedTitles;

public:
    User(const std::string& n) : name(n) {}

    // Пользователь пытается взять книгу
    void takeBook(Library& lib, const std::string& title) {
        lib.borrowBook(*this, title);
    }

    // Пользователь пытается вернуть книгу
    void giveBackBook(Library& lib, const std::string& title) {
        lib.returnBook(*this, title);
    }

    // Добавить книгу в список взятых (вызывается Library)
    void addBorrowed(const std::string& title) {
        borrowedTitles.push_back(title);
        std::cout << "Книга \"" << title << "\" добавлена в список взятых пользователя " << name << ".\n";
    }

    // Удалить книгу из списка взятых (вызывается Library)
    void removeBorrowed(const std::string& title) {
        auto it = std::find(borrowedTitles.begin(), borrowedTitles.end(), title);
        if (it != borrowedTitles.end()) {
            borrowedTitles.erase(it);
            std::cout << "Книга \"" << title << "\" удалена из списка взятых пользователя " << name << ".\n";
        }
    }

    // Показать список взятых книг
    void displayBorrowed() const {
        if (borrowedTitles.empty()) {
            std::cout << "У пользователя " << name << " нет взятых книг.\n";
            return;
        }
        std::cout << "Книги, взятые пользователем " << name << ":\n";
        for (const auto& title : borrowedTitles) {
            std::cout << " - " << title << "\n";
        }
    }

    // Геттер для имени (может пригодиться)
    std::string getName() const { return name; }
};

// Реализация методов Library, которые используют User (должны быть после объявления User)

bool Library::borrowBook(User& user, const std::string& title) {
    Book* book = findBook(title);
    if (book == nullptr) {
        std::cout << "Ошибка: Книга \"" << title << "\" не найдена в библиотеке.\n";
        return false;
    }
    if (!book->getIsAvailable()) {
        std::cout << "Ошибка: Книга \"" << title << "\" уже выдана.\n";
        return false;
    }

    // Если книга найдена и доступна
    book->setIsAvailable(false); // Помечаем книгу как выданную
    user.addBorrowed(title);     // Добавляем книгу в список пользователя
    std::cout << "Пользователь " << user.getName() << " успешно взял книгу \"" << title << "\".\n";
    return true;
}

bool Library::returnBook(User& user, const std::string& title) {
    Book* book = findBook(title);
    if (book == nullptr) {
        std::cout << "Ошибка: Книга \"" << title << "\" не найдена в библиотеке. Возврат невозможен.\n";
        return false;
    }
    if (book->getIsAvailable()) {
        std::cout << "Ошибка: Книга \"" << title << "\" уже находится в библиотеке.\n";
        return false;
    }

    // Если книга найдена и была выдана
    book->setIsAvailable(true);  // Помечаем книгу как доступную
    user.removeBorrowed(title);  // Удаляем книгу из списка пользователя
    std::cout << "Пользователь " << user.getName() << " успешно вернул книгу \"" << title << "\".\n";
    return true;
}

// Пример использования (функция main)
int main() {
    // Создаем библиотеку
    Library lib;

    // Добавляем книги
    lib.addBook(Book("Война и мир", "Лев Толстой"));
    lib.addBook(Book("Мастер и Маргарита", "Михаил Булгаков"));
    lib.addBook(Book("1984", "Джордж Оруэлл"));

    std::cout << "\n";

    // Создаем пользователей
    User alice("Алиса");
    User bob("Боб");

    // Показываем начальное состояние
    lib.displayBooks();
    std::cout << "\n";

    // Пользователи берут книги
    alice.takeBook(lib, "Мастер и Маргарита");
    bob.takeBook(lib, "1984");
    // Попытка взять уже взятую книгу
    alice.takeBook(lib, "1984");
    // Попытка взять несуществующую книгу
    bob.takeBook(lib, "Преступление и наказание");

    std::cout << "\n";

    // Показываем состояние после взятия книг
    lib.displayBooks();
    std::cout << "\n";

    alice.displayBorrowed();
    bob.displayBorrowed();

    std::cout << "\n";

    // Пользователи возвращают книги
    alice.giveBackBook(lib, "Мастер и Маргарита");
    bob.giveBackBook(lib, "1984");

    std::cout << "\n";

    // Финальное состояние
    lib.displayBooks();
    alice.displayBorrowed();
    bob.displayBorrowed();

    return 0;
}