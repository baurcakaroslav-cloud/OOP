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

    // Non-const методи (змінюють стан об'єкта) та параметр const std::string&
    Book& setId(int id);
    Book& setTitle(const std::string& title);
    Book& setPages(int pages);
    void updateInfo(int id, const std::string& title, int pages);

    // Const-методи (не змінюють стан об'єкта)
    int getId() const;
    const std::string& getTitle() const;
    int getPages() const;
    void printInfo() const;
};
