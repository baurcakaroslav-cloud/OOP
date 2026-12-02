#include <iostream>
#include <sstream>
#include <string>
#include <stdexcept>
#include <utility>

using namespace std;

class Plane {
public:
    enum Status { Ready, InFlight, Maintenance };

    // Оператор << та >> не можна зробити методами власного класу Plane, оскільки лівим
    // операндом у виразі (наприклад, cout << p або cin >> p) є об'єкт потоку std::ostream
    // або std::istream, а не об'єкт Plane. Якби це був метод класу Plane, виклик мав би
    // вигляд p << cout, що суперечить стандартному синтаксису потоків C++.
    friend ostream& operator<<(ostream& os, const Plane& p);
    friend istream& operator>>(istream& is, Plane& p);

    friend bool operator==(const Plane& a, const Plane& b);
    friend bool operator!=(const Plane& a, const Plane& b);

    Plane()
        : model_("Empty"),
          maxSpeed_(0.0),
          passengerCapacity_(0),
          flightAltitude_(0),
          fuelCapacity_(0),
          status_(Maintenance) {
        ++objectCount;
        cout << "  [+] Конструктор за замовчуванням: створено \"" << model_
             << "\" (живих: " << objectCount << ")\n";
    }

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
        ++objectCount;
        cout << "  [+] Конструктор з параметрами: створено \"" << model_
             << "\" (живих: " << objectCount << ")\n";
    }

    Plane(const Plane& other)
        : model_(other.model_),
          maxSpeed_(other.maxSpeed_),
          passengerCapacity_(other.passengerCapacity_),
          flightAltitude_(other.flightAltitude_),
          fuelCapacity_(other.fuelCapacity_),
          status_(other.status_) {
        ++objectCount;
        cout << "  [~] Конструктор копіювання: копія \"" << model_
             << "\" (живих: " << objectCount << ")\n";
    }

    Plane(Plane&& other) noexcept
        : model_(move(other.model_)),
          maxSpeed_(other.maxSpeed_),
          passengerCapacity_(other.passengerCapacity_),
          flightAltitude_(other.flightAltitude_),
          fuelCapacity_(other.fuelCapacity_),
          status_(other.status_) {
        other.model_ = "Moved";
        other.maxSpeed_ = 0.0;
        other.passengerCapacity_ = 0;
        other.flightAltitude_ = 0;
        other.fuelCapacity_ = 0;
        other.status_ = Maintenance;
        ++objectCount;
        cout << "  [>] Конструктор переміщення: переміщено \"" << model_
             << "\" (живих: " << objectCount << ")\n";
    }

    ~Plane() {
        --objectCount;
        cout << "  [-] Деструктор: знищено \"" << model_
             << "\" (живих: " << objectCount << ")\n";
    }

    // Унарний оператор - методом класу: змінює знак чисельного показника (maxSpeed_ / fuelCapacity_)
    Plane operator-() const {
        Plane copy(*this);
        copy.maxSpeed_ = -copy.maxSpeed_;
        copy.fuelCapacity_ = -copy.fuelCapacity_;
        return copy;
    }

    // Унарний оператор ! методом класу: повертає true, якщо об'єкт «нульовий» / неактивний
    bool operator!() const {
        return maxSpeed_ <= 0.0 && passengerCapacity_ == 0 && fuelCapacity_ <= 0;
    }

    // Префіксний ++: збільшує швидкість на 10 км/год і паливо на 100 л, повертає *this
    Plane& operator++() {
        maxSpeed_ += 10.0;
        fuelCapacity_ += 100;
        return *this;
    }

    // Постфіксний ++: зберігає копію старого стану, змінює поточний об'єкт, повертає стару копію
    Plane operator++(int) {
        Plane oldCopy(*this);
        ++(*this);
        return oldCopy;
    }

    string getModel() const { return model_; }
    double getMaxSpeed() const { return maxSpeed_; }
    int getPassengerCapacity() const { return passengerCapacity_; }
    int getFlightAltitude() const { return flightAltitude_; }
    int getFuelCapacity() const { return fuelCapacity_; }
    Status getStatus() const { return status_; }

private:
    static int objectCount;

    string model_;
    double maxSpeed_ = 0.0;
    int passengerCapacity_ = 0;
    int flightAltitude_ = 0;
    int fuelCapacity_ = 0;
    Status status_ = Ready;
};

int Plane::objectCount = 0;

// а) operator<< через дружню функцію з поверненням ostream& для ланцюжка
ostream& operator<<(ostream& os, const Plane& p) {
    os << "[" << p.model_ << " | speed=" << p.maxSpeed_
       << " | pax=" << p.passengerCapacity_
       << " | alt=" << p.flightAltitude_
       << " | fuel=" << p.fuelCapacity_ << "]";
    return os;
}

// б) operator>> через дружню функцію з перевіркою даних та виставленням failbit
istream& operator>>(istream& is, Plane& p) {
    string model;
    double speed;
    int pax;
    int alt;
    int fuel;

    if (!(is >> model >> speed >> pax >> alt >> fuel)) {
        is.setstate(ios::failbit);
        return is;
    }

    if (model.empty() || speed <= 0.0 || pax < 0 || alt < 0 || fuel <= 0) {
        is.setstate(ios::failbit);
        return is;
    }

    p.model_ = model;
    p.maxSpeed_ = speed;
    p.passengerCapacity_ = pax;
    p.flightAltitude_ = alt;
    p.fuelCapacity_ = fuel;
    p.status_ = Plane::Ready;
    return is;
}

// г) operator== та operator!= через дружні функції; != виражається через ==
bool operator==(const Plane& a, const Plane& b) {
    return a.maxSpeed_ == b.maxSpeed_ &&
           a.passengerCapacity_ == b.passengerCapacity_ &&
           a.fuelCapacity_ == b.fuelCapacity_;
}

bool operator!=(const Plane& a, const Plane& b) {
    return !(a == b);
}

// г) operator< та operator> через уже наявні оператори без дублювання логіки
bool operator<(const Plane& a, const Plane& b) {
    if (a == b) {
        return false;
    }
    if (a.getMaxSpeed() != b.getMaxSpeed()) {
        return a.getMaxSpeed() < b.getMaxSpeed();
    }
    return a.getFuelCapacity() < b.getFuelCapacity();
}

bool operator>(const Plane& a, const Plane& b) {
    return b < a;
}

// ПОМИЛКА КОМПІЛЯЦІЇ / НЕКОРЕКТНА ПОВЕДІНКА (а):
// Якби operator<< не повертав ostream&, ланцюжок cout << p1 << p2 не скомпілювався б,
// а якби він був методом класу Plane, виклик мав би форму p1 << cout замість cout << p1.
// void badPrint(const Plane& p) { cout << p.getModel(); } // при виклику cout << badPrint(p1) -> помилка

// НЕКОРЕКТНА ПОВЕДІНКА (б): повернення посилання на локальну змінну з постфіксного ++
// Plane& brokenPostfixInc(Plane& p) {
//     Plane temp(p); // локальний об'єкт буде знищено при виході з функції -> висяче посилання!
//     p = ++p;
//     return temp;
// }

int main() {
    // Префіксний ++ ефективніший за постфіксний для користувацьких типів, оскільки змінює об'єкт
    // на місці та повертає посилання на нього без створення додаткової копії старого стану.
    // Оператори == та != варто реалізовувати узгоджено, щоб уникнути суперечливих результатів
    // порівняння, а != виражати через == для усунення дублювання логіки та спрощення підтримки.

    Plane p1("Boeing747", 980.0, 600, 13000, 180000);
    Plane p2("AirbusA320", 870.0, 180, 11900, 24000);
    Plane zeroPlane;

    cout << "\n=== [а] Ланцюжок виведення operator<< ===\n";
    cout << p1 << " || " << p2 << '\n';

    cout << "\n=== [б] Введення operator>> (коректні та некоректні дані) ===\n";
    Plane inputPlane;
    cout << "До введення: " << inputPlane << '\n';

    istringstream validInput("An124 850.0 88 12000 300000");
    validInput >> inputPlane;
    cout << "Після коректного введення (fail=" << validInput.fail() << "): " << inputPlane << '\n';

    istringstream invalidInput("BadPlane -50.0 10 5000 1000");
    invalidInput >> inputPlane;
    cout << "Після некоректного введення (fail=" << invalidInput.fail() << "): " << inputPlane << '\n';

    cout << "\n=== [в] Унарні оператори - та ! ===\n";
    cout << "До унарного -: " << p2 << '\n';
    Plane negP2 = -p2;
    cout << "Після унарного - (новий об'єкт): " << negP2 << '\n';
    cout << "До унарного !: zeroPlane=" << zeroPlane << ", !zeroPlane=" << (!zeroPlane ? "true" : "false")
         << ", !p1=" << (!p1 ? "true" : "false") << '\n';

    cout << "\n=== [г] Оператори порівняння ==, !=, <, > ===\n";
    Plane p1Clone("Boeing747Copy", 980.0, 600, 13000, 180000);
    cout << "p1 == p1Clone: " << (p1 == p1Clone ? "true" : "false")
         << ", p1 != p2: " << (p1 != p2 ? "true" : "false") << '\n';
    cout << "p2 < p1: " << (p2 < p1 ? "true" : "false")
         << ", p1 > p2: " << (p1 > p2 ? "true" : "false") << '\n';

    cout << "\n=== [д] Префіксний ++a та постфіксний a++ ===\n";
    cout << "Початковий стан p2: " << p2 << '\n';

    cout << "Виклик ++p2:\n";
    Plane& refAfterPre = ++p2;
    cout << "Після ++p2 (refAfterPre): " << refAfterPre << '\n';

    cout << "Виклик p2++:\n";
    Plane oldValAfterPost = p2++;
    cout << "Повернуте старе значення з p2++: " << oldValAfterPost << '\n';
    cout << "Поточний стан p2 після p2++: " << p2 << '\n';

    cout << "\n=== Завершення main() ===\n";
    return 0;
}
