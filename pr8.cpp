#include <iostream>
#include <string>
#include <stdexcept>
#include <utility>

using namespace std;

class Plane {
public:
    enum Status { Ready, InFlight, Maintenance };

    // Дружня функція має прямий доступ до приватних членів Plane, бо оголошення friend
    // у тілі класу явно надає їй цей привілей з боку автора класу (це не порушення
    // інкапсуляції випадковим кодом, а контрольований контракт). Вона не є методом класу
    // і викликається без об'єкта-отримувача, тому не отримує неявного вказівника this.
    friend Plane operator+(const Plane& a, const Plane& b);
    friend Plane operator*(const Plane& p, double factor);
    friend Plane operator*(double factor, const Plane& p);

    Plane(const string& model,
          double maxSpeed,
          int passengerCapacity,
          int flightAltitude,
          int fuelCapacity,
          Status status = Ready)
        : model_(model),
          maxSpeed_(maxSpeed),
          passengerCapacity_(passengerCapacity),
          flightAltitude_(flightAltitude),
          fuelCapacity_(fuelCapacity),
          status_(status) {
        if (maxSpeed <= 0 || passengerCapacity < 0 || flightAltitude < 0 || fuelCapacity <= 0) {
            throw invalid_argument("Invalid plane parameters.");
        }
        ++objectCount;
        cout << "  [+] Конструктор Plane: створено \"" << model_
             << "\" (живих об'єктів: " << objectCount << ")\n";
    }

    Plane(const Plane& other)
        : model_(other.model_),
          maxSpeed_(other.maxSpeed_),
          passengerCapacity_(other.passengerCapacity_),
          flightAltitude_(other.flightAltitude_),
          fuelCapacity_(other.fuelCapacity_),
          status_(other.status_) {
        ++objectCount;
        cout << "  [+] Конструктор копіювання Plane: скопійовано \"" << model_
             << "\" (живих об'єктів: " << objectCount << ")\n";
    }

    Plane(Plane&& other) noexcept
        : model_(move(other.model_)),
          maxSpeed_(other.maxSpeed_),
          passengerCapacity_(other.passengerCapacity_),
          flightAltitude_(other.flightAltitude_),
          fuelCapacity_(other.fuelCapacity_),
          status_(other.status_) {
        other.maxSpeed_ = 0;
        other.passengerCapacity_ = 0;
        other.flightAltitude_ = 0;
        other.fuelCapacity_ = 0;
        ++objectCount;
        cout << "  [+] Конструктор переміщення Plane: переміщено \"" << model_
             << "\" (живих об'єктів: " << objectCount << ")\n";
    }

    ~Plane() {
        --objectCount;
        cout << "  [-] Деструктор Plane: знищено \"" << model_
             << "\" (живих об'єктів: " << objectCount << ")\n";
    }

    static int getObjectCount() { return objectCount; }

    // Публічні геттери для роботи звичайної (не дружньої) функції operator==
    string getModel() const { return model_; }
    double getMaxSpeed() const { return maxSpeed_; }
    int getPassengerCapacity() const { return passengerCapacity_; }
    int getFlightAltitude() const { return flightAltitude_; }
    int getFuelCapacity() const { return fuelCapacity_; }
    Status getStatus() const { return status_; }

    void print() const {
        cout << "  [" << model_ << "] Швидкість: " << maxSpeed_ << " км/год"
             << ", Пасажири: " << passengerCapacity_
             << ", Висота: " << flightAltitude_ << " м"
             << ", Паливо: " << fuelCapacity_ << " л\n";
    }

private:
    static int objectCount;

    string model_;
    double maxSpeed_ = 0;
    int passengerCapacity_ = 0;
    int flightAltitude_ = 0;
    int fuelCapacity_ = 0;
    Status status_ = Ready;
};

int Plane::objectCount = 0;

// а) operator+ через дружню функцію для двох об'єктів класу
Plane operator+(const Plane& a, const Plane& b) {
    double avgSpeed = (a.maxSpeed_ + b.maxSpeed_) / 2.0;
    int totalPax = a.passengerCapacity_ + b.passengerCapacity_;
    int maxAlt = (a.flightAltitude_ > b.flightAltitude_) ? a.flightAltitude_ : b.flightAltitude_;
    int totalFuel = a.fuelCapacity_ + b.fuelCapacity_;
    return Plane(a.model_ + "+" + b.model_, avgSpeed, totalPax, maxAlt, totalFuel, Plane::Ready);
}

// б) operator* через дружню функцію: об'єкт * число
Plane operator*(const Plane& p, double factor) {
    if (factor <= 0) {
        throw invalid_argument("Factor must be positive.");
    }
    return Plane(p.model_ + " (x" + to_string(factor) + ")",
                 p.maxSpeed_ * factor,
                 p.passengerCapacity_,
                 p.flightAltitude_,
                 static_cast<int>(p.fuelCapacity_ * factor),
                 p.status_);
}

// б) operator* через дружню функцію: число * об'єкт
Plane operator*(double factor, const Plane& p) {
    return p * factor;
}

// в) operator== через звичайну функцію (не friend) — лише через публічні геттери
bool operator==(const Plane& a, const Plane& b) {
    return a.getModel() == b.getModel() &&
           a.getMaxSpeed() == b.getMaxSpeed() &&
           a.getFuelCapacity() == b.getFuelCapacity();
}

// ПОМИЛКА КОМПІЛЯЦІЇ (а): не можна перевантажити оператор лише для фундаментальних типів
// або вигадати новий оператор у C++ (наприклад, **):
// int operator+(int a, int b) { return a + b; } // error: 'int operator+(int, int)' must have an argument of class or enumerated type
// Plane operator**(const Plane& a, const Plane& b); // error: expected unqualified-id before '**' token

// ПОМИЛКА КОМПІЛЯЦІЇ (б): звичайна (не дружня) функція не має доступу до приватного поля:
// bool badCompare(const Plane& a, const Plane& b) { return a.fuelCapacity_ == b.fuelCapacity_; } // error: 'int Plane::fuelCapacity_' is private

int main() {
    // operator+ повертає новий об'єкт за значенням, а не посилання, бо результат додавання двох
    // об'єктів є новим тимчасовим значенням, а локальний об'єкт усередині operator+ буде знищено
    // після виходу з функції (повернення посилання на нього дало б висяче посилання / dangling reference).
    // Для оператора + обрано дружню функцію, а не метод класу, щоб симетрично працювати з обома
    // операндами та уникнути несиметричної залежності лише від лівого операнда.

    Plane p1("Boeing 747", 980, 600, 13000, 180000);
    Plane p2("Airbus A320", 870, 180, 11900, 24000);
    Plane p3("Cessna 172", 300, 4, 4000, 210);

    cout << "=== Початкові об'єкти ===\n";
    p1.print();
    p2.print();
    p3.print();

    cout << "\n--- [а] Виклик a + b ---\n";
    Plane sum12 = p1 + p2;
    cout << "Результат p1 + p2:\n";
    sum12.print();

    cout << "\n--- [б] Змішані операнди: obj * 1.5 та 0.5 * obj ---\n";
    cout << "До множення p2:\n";
    p2.print();
    Plane scaledRight = p2 * 1.5;
    cout << "Після p2 * 1.5:\n";
    scaledRight.print();
    Plane scaledLeft = 0.5 * p2;
    cout << "Після 0.5 * p2:\n";
    scaledLeft.print();

    cout << "\n--- [в] Звичайна функція operator== через публічні геттери ---\n";
    Plane p1Copy = p1;
    cout << "p1 == p2: " << (p1 == p2 ? "true" : "false") << "\n";
    cout << "p1 == p1Copy: " << (p1 == p1Copy ? "true" : "false") << "\n";

    cout << "\n--- [г] Ланцюжок (p1 + p2 + p3), явний виклик operator+(p1, p2) та int + int ---\n";
    cout << "Початок обчислення ланцюжка p1 + p2 + p3:\n";
    Plane chainSum = p1 + p2 + p3;
    cout << "Кінець виразу p1 + p2 + p3 (проміжні тимчасові об'єкти вже знищено):\n";
    chainSum.print();

    cout << "\nЯвний виклик operator+(p1, p2):\n";
    Plane explicitSum = operator+(p1, p2);
    explicitSum.print();

    int a = 15, b = 27;
    int builtinIntSum = a + b; // вбудований оператор додавання фундаментальних типів int
    cout << "\nВбудований оператор для фундаментальних типів: " << a << " + " << b << " = " << builtinIntSum << "\n";

    cout << "\n=== Завершення main() (знищення іменованих об'єктів) ===\n";
    return 0;
}
