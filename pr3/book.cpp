#include "Book.h"
#include <iostream>

// Параметризований конструктор зі списком ініціалізації
Book::Book(int id, const std::string& title, int pages)
    : id(id), title(title), pages(pages) {
    std::cout << "[Конструктор параметризований] Створено об'єкт ID=" << this->id
              << " (\"" << this->title << "\", " << this->pages << " стор.)\n";
}

// Делегуючий конструктор за замовчуванням
Book::Book() : Book(0, "Без назви", 0) {
    std::cout << "[Конструктор за замовчуванням] Делегування виконано для ID="
              << this->id << "\n";
}

// Деструктор
Book::~Book() {
    std::cout << "[Деструктор] Знищено об'єкт ID=" << this->id
              << " (\"" << this->title << "\")\n";
}

// Ланцюжкові сеттери (повертають посилання на поточний об'єкт *this)
Book& Book::setId(int id) {
    if (id >= 0) {
        this->id = id;
    }
    return *this;
}

Book& Book::setTitle(const std::string& title) {
    if (!title.empty()) {
        this->title = title;
    }
    return *this;
}

Book& Book::setPages(int pages) {
    if (pages >= 0) {
        this->pages = pages;
    }
    return *this;
}

// Метод із демонстрацією явного звернення через this-> при збігу імен параметрів і полів
void Book::updateInfo(int id, const std::string& title, int pages) {
    if (id >= 0) {
        this->id = id;
    }
    if (!title.empty()) {
        this->title = title;
    }
    if (pages >= 0) {
        this->pages = pages;
    }
}

void Book::printInfo() const {
    std::cout << "  -> Книга [ID=" << this->id << "]: \"" << this->title
              << "\", сторінок: " << this->pages << "\n";
}
