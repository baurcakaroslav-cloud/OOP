#include <iostream>
#include <string>
#include <stdexcept>
#include <utility>

using namespace std;

// Попереднє оголошення допоміжного класу для оголошення дружнього методу
class FlightInspector;

class Plane {
public:
    // Конструктор з параметрами
    Plane(const string& model,
          const string& manufacturer,
          const string& aircraftType,
          double maxSpeed,
          int passengerCapacity,
          int flightAltitude,
          int fuelCapacity) {
        setModel(model);
        setManufacturer(manufacturer);
        setAircraftType(aircraftType);
        setMaxSpeed(maxSpeed);
        setPassengerCapacity(passengerCapacity);
        setFlightAltitude(flightAltitude);
        setFuelCapacity(fuelCapacity);

        ++objectCount;
    }

    // Конструктор копіювання
    Plane(const Plane& other)
        : model_(other.model_),
          manufacturer_(other.manufacturer_),
          aircraftType_(other.aircraftType_),
          maxSpeed_(other.maxSpeed_),
          passengerCapacity_(other.passengerCapacity_),
          flightAltitude_(other.flightAltitude_),
          fuelCapacity_(other.fuelCapacity_) {
        ++objectCount;
    }

    // Конструктор переміщення
    Plane(Plane&& other) noexcept
        : model_(move(other.model_)),
          manufacturer_(move(other.manufacturer_)),
          aircraftType_(move(other.aircraftType_)),
          maxSpeed_(other.maxSpeed_),
          passengerCapacity_(other.passengerCapacity_),
          flightAltitude_(other.flightAltitude_),
          fuelCapacity_(other.fuelCapacity_) {
        other.maxSpeed_ = 0;
        other.passengerCapacity_ = 0;
        other.flightAltitude_ = 0;
        other.fuelCapacity_ = 0;
        ++objectCount;
    }

    // Деструктор
    ~Plane() {
        --objectCount;
    }

    // Статичний метод: звертається лише до статичних членів (не має доступу до this)
    static int getObjectCount() {
        // ПОМИЛКА КОМПІЛЯЦІЇ: звернення до нестатичного члена класу зі статичного методу
        // return model_; // error: invalid use of member 'Plane::model_' in static member function
        return objectCount;
    }

    // Дружня функція (не є методом жодного класу)
    friend double compareMaxSpeed(const Plane& a, const Plane& b);

    // Дружній клас: усі методи FlightInspector мають доступ до закритих членів Plane
    friend class FlightInspector;

    // Дружній метод: лише конкретний метод refuelToReserve класу FlightInspector є другом Plane
    friend void FlightInspector::refuelToReserve(Plane& plane, int addedFuel);

    // Геттери
    string getModel() const { return model_; }
    string getManufacturer() const { return manufacturer_; }
    string getAircraftType() const { return aircraftType_; }
    double getMaxSpeed() const { return maxSpeed_; }
    int getPassengerCapacity() const { return passengerCapacity_; }
    int getFlightAltitude() const { return flightAltitude_; }
    int getFuelCapacity() const { return fuelCapacity_; }

    // Сеттери з валідацією
    void setModel(const string& model) {
        if (model.empty()) {
            throw invalid_argument("Model cannot be empty.");
        }
        if (model.length() > 50) {
            throw invalid_argument("Model cannot exceed 50 characters.");
        }
        model_ = model;
    }

    void setManufacturer(const string& manufacturer) {
        if (manufacturer.empty()) {
            throw invalid_argument("Manufacturer cannot be empty.");
        }
        if (manufacturer.length() > 50) {
            throw invalid_argument("Manufacturer cannot exceed 50 characters.");
        }
        manufacturer_ = manufacturer;
    }

    void setAircraftType(const string& aircraftType) {
        if (aircraftType.empty()) {
            throw invalid_argument("Aircraft type cannot be empty.");
        }
        if (aircraftType != "Military" &&
            aircraftType != "Commercial" &&
            aircraftType != "Private" &&
            aircraftType != "Cargo") {
            throw invalid_argument("Aircraft type must be 'Military', 'Commercial', 'Private', or 'Cargo'.");
        }
        aircraftType_ = aircraftType;
    }

    void setMaxSpeed(double maxSpeed) {
        if (maxSpeed <= 0) {
            throw invalid_argument("Max speed must be a positive value.");
        }
        maxSpeed_ = maxSpeed;
    }

    void setPassengerCapacity(int passengerCapacity) {
        if (passengerCapacity < 0) {
            throw invalid_argument("Passenger capacity cannot be negative.");
        }
        if (passengerCapacity > 1000) {
            throw invalid_argument("Passenger capacity is unrealistically high.");
        }
        passengerCapacity_ = passengerCapacity;
    }

    void setFlightAltitude(int flightAltitude) {
        if (flightAltitude < 0) {
            throw invalid_argument("Flight altitude cannot be negative.");
        }
        if (flightAltitude > 25000) {
            throw invalid_argument("Flight altitude is unrealistically high.");
        }
        flightAltitude_ = flightAltitude;
    }

    void setFuelCapacity(int fuelCapacity) {
        if (fuelCapacity <= 0) {
            throw invalid_argument("Fuel capacity must be a positive value.");
        }
        fuelCapacity_ = fuelCapacity;
    }

    void printDetails() const {
        cout << "[" << model_ << " | " << manufacturer_ << " | " << aircraftType_
             << "] Speed: " << maxSpeed_ << " km/h"
             << ", Pax: " << passengerCapacity_
             << ", Alt: " << flightAltitude_ << " m"
             << ", Fuel: " << fuelCapacity_ << " L\n";
    }

private:
    static int objectCount;

    string model_;
    string manufacturer_;
    string aircraftType_;
    double maxSpeed_ = 0;
    int passengerCapacity_ = 0;
    int flightAltitude_ = 0;
    int fuelCapacity_ = 0;
};

int Plane::objectCount = 0;

// Дружня функція: напряму звертається до закритого поля maxSpeed_ обох об'єктів
double compareMaxSpeed(const Plane& a, const Plane& b) {
    return a.maxSpeed_ - b.maxSpeed_;
}

// Звичайна функція, яка НЕ є другом класу Plane
double unauthorizedSpeedCheck(const Plane& p) {
    // ПОМИЛКА КОМПІЛЯЦІЇ: функція не оголошена як friend у класі Plane
    // return p.maxSpeed_; // error: 'double Plane::maxSpeed_' is private within this context
    return p.getMaxSpeed();
}

// Повне визначення допоміжного класу FlightInspector нижче за текстом
class FlightInspector {
public:
    // Метод дружнього класу: напряму читає та оновлює закриті поля без getter/setter
    void inspectAndBalance(Plane& plane, double speedDelta) const {
        if (plane.maxSpeed_ + speedDelta <= 0) {
            throw invalid_argument("Resulting max speed must be positive.");
        }
        plane.maxSpeed_ += speedDelta;
        if (plane.flightAltitude_ + 500 <= 25000) {
            plane.flightAltitude_ += 500;
        }
    }

    // Оголошення методу, який є другом Plane (визначення нижче після повного опису Plane)
    void refuelToReserve(Plane& plane, int addedFuel);
};

// Визначення дружнього методу після повного визначення класу Plane
void FlightInspector::refuelToReserve(Plane& plane, int addedFuel) {
    if (addedFuel <= 0) {
        throw invalid_argument("Added fuel must be positive.");
    }
    plane.fuelCapacity_ += addedFuel;
}

int main() {
    Plane p1("Boeing 747", "Boeing", "Commercial", 988, 660, 13000, 183380);
    Plane p2("F-22 Raptor", "Lockheed Martin", "Military", 2410, 1, 20000, 8200);
    FlightInspector inspector;

    cout << "=== Стан об'єктів ДО дій ===\n";
    p1.printDetails();
    p2.printDetails();

    // 1. Виклик дружньої функції
    // Обрано friend, оскільки порівняння двох об'єктів за закритими полями логічно належить зовнішній симетричній операції,
    // а не одному з об'єктів чи зайвому розширенню публічного інтерфейсу класу.
    double diff = compareMaxSpeed(p1, p2);
    cout << "\n[1] Дружня функція compareMaxSpeed(p1, p2): різниця макс. швидкості = " << diff << " km/h\n";
    cout << "Стан p1 і p2 ПІСЛЯ дружньої функції (стан не змінювався):\n";
    p1.printDetails();
    p2.printDetails();

    // 2. Виклик методу дружнього класу
    // Обрано friend, оскільки інспектор тісно взаємодіє з внутрішніми параметрами польоту одразу у зв'язці без публічних сетерів для корекції.
    inspector.inspectAndBalance(p1, 25.0);
    cout << "\n[2] Метод дружнього класу inspectAndBalance(p1, +25.0):\n";
    p1.printDetails();

    // 3. Виклик дружнього методу
    // Обрано friend замість дружнього класу чи публічного методу, щоб надати доступ до паливного поля лише конкретній операції дозаправки.
    inspector.refuelToReserve(p2, 1500);
    cout << "\n[3] Дружній метод refuelToReserve(p2, +1500):\n";
    p2.printDetails();

    // Перевірка недружньої функції (використовує публічний геттер)
    cout << "\nНедружня функція unauthorizedSpeedCheck(p1): " << unauthorizedSpeedCheck(p1) << " km/h\n";

    return 0;
}
