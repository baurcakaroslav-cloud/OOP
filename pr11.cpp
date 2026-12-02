#include <iostream>
#include <string>
#include <stdexcept>
#include <utility>

using namespace std;

// Оператор перетворення типу (наприклад, operator double() const) не вказує тип, що повертається,
// оскільки ім'я оператора вже є назвою цільового типу — дублювання типу повернення було б
// надлишковим і суперечило б синтаксису мови C++. Його не можна зробити дружньою вільною
// функцією, бо стандарт C++ дозволяє визначати оператори перетворення лише як нестатичні
// методи класу.
class FlightRange {
public:
    // Конструктор перетворення з базового типу (int -> FlightRange).
    // Позначений explicit, щоб уникнути випадкових неявних перетворень на кшталт FlightRange r = 500;
    explicit FlightRange(int baseKm)
        : model_("BaseRoute"),
          distanceKm_(static_cast<double>(baseKm)),
          reserveFactor_(1.0) {
        if (baseKm < 0) {
            throw invalid_argument("Distance cannot be negative.");
        }
        ++liveObjects_;
        cout << "  [+] Конструктор перетворення (int): створено \"" << model_
             << "\" (" << distanceKm_ << " км, живих: " << liveObjects_ << ")\n";
    }

    FlightRange(const string& model, double distanceKm, double reserveFactor = 1.0)
        : model_(model),
          distanceKm_(distanceKm),
          reserveFactor_(reserveFactor) {
        if (distanceKm < 0.0 || reserveFactor <= 0.0) {
            throw invalid_argument("Invalid flight range parameters.");
        }
        ++liveObjects_;
        cout << "  [+] Конструктор з параметрами: створено \"" << model_
             << "\" (" << distanceKm_ << " км, живих: " << liveObjects_ << ")\n";
    }

    FlightRange(const FlightRange& other)
        : model_(other.model_ + "_copy"),
          distanceKm_(other.distanceKm_),
          reserveFactor_(other.reserveFactor_) {
        ++liveObjects_;
        cout << "  [~] Конструктор копіювання: створено \"" << model_
             << "\" (живих: " << liveObjects_ << ")\n";
    }

    FlightRange(FlightRange&& other) noexcept
        : model_(move(other.model_)),
          distanceKm_(other.distanceKm_),
          reserveFactor_(other.reserveFactor_) {
        other.model_ = "Moved";
        other.distanceKm_ = 0.0;
        other.reserveFactor_ = 1.0;
        ++liveObjects_;
        cout << "  [>] Конструктор переміщення: переміщено \"" << model_
             << "\" (живих: " << liveObjects_ << ")\n";
    }

    ~FlightRange() {
        --liveObjects_;
        cout << "  [-] Деструктор: знищено \"" << model_
             << "\" (живих: " << liveObjects_ << ")\n";
    }

    // а) Неявне перетворення у double (ефективна дальність із урахуванням резерву)
    operator double() const {
        return distanceKm_ * reserveFactor_;
    }

    // б) та г) Явне перетворення в int (з відкиданням дробової частини) через static_cast<int>(obj)
    explicit operator int() const {
        return static_cast<int>(distanceKm_ * reserveFactor_);
    }

    // в) explicit operator bool() const: true, якщо дальність ненульова
    explicit operator bool() const {
        return (distanceKm_ * reserveFactor_) > 0.0;
    }

    // д) Перетворення у std::string (текстове подання об'єкта)
    operator string() const {
        return "[" + model_ + " | dist=" + to_string(distanceKm_) +
               " | factor=" + to_string(reserveFactor_) + "]";
    }

    string getModel() const { return model_; }
    double getDistanceKm() const { return distanceKm_; }
    double getReserveFactor() const { return reserveFactor_; }

private:
    static int liveObjects_;

    string model_;
    double distanceKm_ = 0.0;
    double reserveFactor_ = 1.0;
};

int FlightRange::liveObjects_ = 0;

void printEffectiveRange(double km) {
    cout << "  [printEffectiveRange(double)] Отримано значення: " << km << " км\n";
}

// Функція перевантажена для кількох цільових типів для демонстрації неоднозначності при перетвореннях
void inspectMetric(int val) {
    cout << "  [inspectMetric(int)] " << val << "\n";
}

void inspectMetric(long val) {
    cout << "  [inspectMetric(long)] " << val << "\n";
}

// Допоміжна структура з двома неявними перетвореннями для ілюстрації неоднозначності
struct AmbiguousMetric {
    operator int() const { return 10; }
    operator double() const { return 10.5; }
};

void consumeLong(long x) {
    cout << x << "\n";
}

int main() {
    // Ключове слово explicit запобігає небажаним неявним перетворенням у контекстах, де вони можуть
    // приховати помилку або спричинити неоднозначність, вимагаючи усвідомленого приведення типу.
    // Оператор перетворення перетворює об'єкт класу в інший тип (клас -> інший тип), а конструктор
    // перетворення створює об'єкт класу з іншого типу (інший тип -> клас).

    // ПОМИЛКА КОМПІЛЯЦІЇ (а): неявне перетворення заборонене через explicit:
    // FlightRange rImplicitFromInt = 1200; // error: conversion from 'int' to non-scalar type 'FlightRange' requested
    // FlightRange probe("Probe", 500.0, 1.0);
    // bool bImplicit = probe; // error: cannot convert 'FlightRange' to 'bool' in initialization

    // ПОМИЛКА КОМПІЛЯЦІЇ / НЕОДНОЗНАЧНІСТЬ (б): неоднозначний виклик при наявності operator int() і operator double()
    // для перевантаженої функції з параметрами int та long:
    // struct DualConv { operator int() const { return 1; } operator double() const { return 1.0; } };
    // DualConv dObj;
    // inspectMetric(dObj); // error: call of overloaded 'inspectMetric(DualConv&)' is ambiguous

    cout << "=== 1. Створення об'єктів та [д] конструктор перетворення FlightRange(int) ===\n";
    FlightRange route1("Kyiv-Warsaw", 689.75, 1.15);
    FlightRange emptyRoute("EmptyRoute", 0.0, 1.0);
    FlightRange fromIntRoute(1500);
    cout << "Створено з int: " << static_cast<string>(fromIntRoute) << "\n";

    cout << "\n=== 2. [а] Неявне перетворення у double (функція та присвоєння) ===\n";
    cout << "До дії: " << static_cast<string>(route1) << "\n";
    printEffectiveRange(route1);
    double effectiveKm = route1;
    cout << "Після double effectiveKm = route1: " << effectiveKm << "\n";

    cout << "\n=== 3. [б, г] Явне перетворення explicit operator int() через static_cast<int> ===\n";
    cout << "До static_cast<int>: effectiveKm = " << effectiveKm << "\n";
    int truncatedKm = static_cast<int>(route1);
    cout << "Після static_cast<int>(route1) (відкидання дробової частини): " << truncatedKm << "\n";

    cout << "\n=== 4. [в] Перевірка explicit operator bool() в умові if ===\n";
    if (route1) {
        cout << "До дії: route1 активний (if (route1) -> true)\n";
    }
    if (!emptyRoute) {
        cout << "Після перевірки: emptyRoute нульовий (if (emptyRoute) -> false)\n";
    }

    cout << "\n=== 5. [д] Перетворення у std::string ===\n";
    string infoBefore = static_cast<string>(route1);
    cout << "До дії: " << infoBefore << "\n";
    string infoAfter = route1;
    cout << "Після неявного перетворення у string: " << infoAfter << "\n";

    cout << "\n=== 6. Демонстрація виклику inspectMetric з int ===\n";
    inspectMetric(truncatedKm);

    cout << "\n=== Завершення main() ===\n";
    return 0;
}
