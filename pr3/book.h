#pragma once

#include <string>

class Book {
private:
    int id;
    std::string title;
    int pages{}; // Ініціалізація за замовчуванням (= {})

public:
    // Конструктори та деструктор
    Book(int id, const std::string& title, int pages);
    Book();
    ~Book();

    // Сеттери, що повертають *this для ланцюжкових викликів (Book&)
    Book& setId(int id);
    Book& setTitle(const std::string& title);
    Book& setPages(int pages);

    // Метод, що явно звертається до полів через вказівник this->
    void updateInfo(int id, const std::string& title, int pages);

    // Метод виведення стану об'єкта
    void printInfo() const;
};
