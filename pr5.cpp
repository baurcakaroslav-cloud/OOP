#include <iostream>
#include <string>
#include <stdexcept>

using namespace std;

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
        cout << "Model: " << getModel()
             << " | Manufacturer: " << getManufacturer()
             << " | Type: " << getAircraftType()
             << " | Max Speed: " << getMaxSpeed() << " km/h\n";
    }

private:
    static int objectCount; // У C++17 також можна: inline static int objectCount = 0;

    string model_;
    string manufacturer_;
    string aircraftType_;
    double maxSpeed_ = 0;
    int passengerCapacity_ = 0;
    int flightAltitude_ = 0;
    int fuelCapacity_ = 0;
};

// Ініціалізація статичної змінної поза класом
int Plane::objectCount = 0;

int main() {
    cout << "Initial count: " << Plane::getObjectCount() << endl;

    Plane p1("Boeing 747", "Boeing", "Commercial", 988, 660, 13000, 183380);
    cout << "After creating p1: " << Plane::getObjectCount() << endl;

    Plane p2("F-22 Raptor", "Lockheed Martin", "Military", 2410, 1, 20000, 8200);
    cout << "After creating p2: " << Plane::getObjectCount() << endl;

    // Вкладена область видимості
    {
        Plane p3("Cessna 172", "Cessna", "Private", 302, 4, 4000, 212);
        cout << "Inside inner block after creating p3: " << Plane::getObjectCount() << endl;

        // Демонстрація двох способів виклику статичного методу:
        cout << "Call via class name: " << Plane::getObjectCount() << endl;
        cout << "Call via object p3:   " << p3.getObjectCount() << endl;
    } // Тут p3 знищується, деструктор викликає --objectCount

    cout << "After exiting inner block (p3 destroyed): " << Plane::getObjectCount() << endl;

    return 0;
} // Тут знищуються p2 та p1
