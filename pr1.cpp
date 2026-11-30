#include <iostream>
#include <string>

class Book {
private:
    int id_;
    std::string title_;
    std::string author_;
    int pages_;

public:
    // Публічні гетери
    int getId() const {
        return id_;
    }

    std::string getTitle() const {
        return title_;
    }

    std::string getAuthor() const {
        return author_;
    }

    int getPages() const {
        return pages_;
    }

    // Публічні сеттери з валідацією
    void setId(int id) {
        if (id < 0) {
            std::cout << "[Помилка валідації] ID не може бути від'ємним!\n";
            return;
        }
        id_ = id;
    }

    void setTitle(const std::string& title) {
        if (title.empty()) {
            std::cout << "[Помилка валідації] Назва книги не може бути порожньою!\n";
            return;
        }
        title_ = title;
    }

    void setAuthor(const std::string& author) {
        if (author.empty()) {
            std::cout << "[Помилка валідації] Ім'я автора не може бути порожнім!\n";
            return;
        }
        author_ = author;
    }

    void setPages(int pages) {
        if (pages <= 0) {
            std::cout << "[Помилка валідації] Кількість сторінок має бути більшою за 0!\n";
            return;
        }
        pages_ = pages;
    }
};

int main() {
    // Створення об'єкта за допомогою звичайного конструктора за замовчуванням
    Book book;

    std::cout << "--- Перевірка валідації сеттерів ---\n";
    book.setId(-5);
    book.setTitle("");
    book.setAuthor("");
    book.setPages(0);

    std::cout << "\n--- Заповнення коректними даними через сеттери ---\n";
    book.setId(101);
    book.setTitle("Об'єктно-орієнтоване програмування на C++");
    book.setAuthor("Б'ярн Страуструп");
    book.setPages(420);

    std::cout << "\n--- Виведення даних через гетери ---\n";
    std::cout << "ID книги: " << book.getId() << "\n";
    std::cout << "Назва: " << book.getTitle() << "\n";
    std::cout << "Автор: " << book.getAuthor() << "\n";
    std::cout << "Кількість сторінок: " << book.getPages() << "\n";

    return 0;
}
