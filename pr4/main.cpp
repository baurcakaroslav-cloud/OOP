#include <iostream>
#include "Book.h"

int main() {
    std::cout << "--- Створення об'єктів ---\n";
    Book b1; // Неконстантний об'єкт (конструктор за замовчуванням)
    Book b2(101, "Об'єктно-орієнтоване програмування", 420); // Неконстантний об'єкт
    const Book b3(102, "Алгоритми та структури даних", 560); // Константний об'єкт

    std::cout << "\n=== Стан об'єктів ДО зміни ===\n";
    b1.printInfo();
    b2.printInfo();
    b3.printInfo(); // Виклик const-методу на const-об'єкті дозволений

    // Ланцюжковий виклик сеттерів для b1
    b1.setId(201).setTitle("Чистий код").setPages(464);

    // Зміна стану b2
    b2.updateInfo(202, "Сучасний C++17", 390);

    // Помилка компіляції: 'this' argument to member function 'setPages' has type 'const Book',
    // but function is not marked const (неможливо викликати non-const метод на const-об'єкті b3):
    // b3.setPages(600);

    std::cout << "\n=== Стан об'єктів ПІСЛЯ зміни ===\n";
    b1.printInfo();
    b2.printInfo();
    b3.printInfo();

    std::cout << "\nЧитання полів через const-геттери для b3: ID="
              << b3.getId() << ", назва=\"" << b3.getTitle()
              << "\", сторінок=" << b3.getPages() << "\n";

    std::cout << "\n--- Завершення main() ---\n";
    return 0;
}
