#include <iostream>
#include <vector>
#include <cstring>
#include <stdexcept>
#include <utility>

using namespace std;

class FlightRange {
public:
    explicit FlightRange(int value, const char* label = "без назви")
        : value_(value),
          label_(nullptr) {
        if (value < 0) {
            throw invalid_argument("Flight range value cannot be negative.");
        }
        copyLabel(label != nullptr ? label : "без назви");
        ++liveObjects_;
        cout << "  [+] Конструктор(int, label): створено \"" << label_
             << "\" (val=" << value_ << ", addr=" << static_cast<const void*>(label_)
             << ", живих: " << liveObjects_ << ")\n";
    }

    explicit FlightRange(double) = delete;

    // Глибоке копіювання
    FlightRange(const FlightRange& other)
        : value_(other.value_),
          label_(nullptr) {
        copyLabel(other.label_ != nullptr ? other.label_ : "переміщено");
        ++liveObjects_;
        cout << "  [~] Конструктор копіювання: створено \"" << label_
             << "\" (val=" << value_ << ", addr=" << static_cast<const void*>(label_)
             << ", живих: " << liveObjects_ << ")\n";
    }

    // а) Конструктор переміщення: забирає label_ у other і залишає там nullptr
    FlightRange(FlightRange&& other) noexcept
        : value_(other.value_),
          label_(other.label_) {
        other.label_ = nullptr;
        other.value_ = 0;
        ++liveObjects_;
        cout << "  [>>] Конструктор переміщення: забрано \""
             << (label_ ? label_ : "null") << "\" (val=" << value_
             << ", addr=" << static_cast<const void*>(label_)
             << ", живих: " << liveObjects_ << ")\n";
    }

    // Оператор присвоювання копіюванням
    FlightRange& operator=(const FlightRange& other) {
        cout << "  [=] Оператор присвоювання копіюванням для \""
             << (label_ ? label_ : "moved/null") << "\" <- \""
             << (other.label_ ? other.label_ : "moved/null") << "\"\n";
        if (this == &other) {
            return *this;
        }
        const char* src = (other.label_ != nullptr) ? other.label_ : "переміщено";
        size_t len = strlen(src);
        char* newBuf = new char[len + 1];
        memcpy(newBuf, src, len + 1);

        delete[] label_;
        label_ = newBuf;
        value_ = other.value_;
        return *this;
    }

    // б) Оператор присвоювання переміщенням із перевіркою самоприсвоювання та звільненням пам'яті
    FlightRange& operator=(FlightRange&& other) noexcept {
        cout << "  [>>=] Оператор присвоювання переміщенням для \""
             << (label_ ? label_ : "moved/null") << "\" <- \""
             << (other.label_ ? other.label_ : "moved/null") << "\"\n";
        if (this == &other) {
            cout << "      (самоприсвоювання виявлено — стан збережено)\n";
            return *this;
        }
        delete[] label_;
        label_ = other.label_;
        value_ = other.value_;

        other.label_ = nullptr;
        other.value_ = 0;
        return *this;
    }

    ~FlightRange() {
        cout << "  [-] Деструктор: знищується \"" << (label_ ? label_ : "moved/null")
             << "\", addr=" << static_cast<const void*>(label_) << "\n";
        delete[] label_;
        label_ = nullptr;
        --liveObjects_;
        cout << "      (залишилось живих об'єктів: " << liveObjects_ << ")\n";
    }

    // в) Безпечна робота printInfo() для об'єкта, з якого перемістили дані
    void printInfo() const {
        if (label_ == nullptr) {
            cout << "  [FlightRange] value=" << value_
                 << ", label=<переміщено / nullptr>, addr=nullptr\n";
        } else {
            cout << "  [FlightRange] value=" << value_
                 << ", label=\"" << label_
                 << "\", addr=" << static_cast<const void*>(label_) << "\n";
        }
    }

    int getValue() const { return value_; }
    const char* getLabel() const { return label_; }

private:
    static int liveObjects_;

    int value_;
    char* label_;

    void copyLabel(const char* src) {
        size_t len = strlen(src);
        label_ = new char[len + 1];
        memcpy(label_, src, len + 1);
    }
};

int FlightRange::liveObjects_ = 0;

void probe(const FlightRange& obj) {
    cout << "  -> Викликано probe(const FlightRange&): ";
    obj.printInfo();
}

void probe(FlightRange&& obj) {
    cout << "  -> Викликано probe(FlightRange&&): ";
    obj.printInfo();
}

FlightRange makeLocalRange() {
    cout << "  [makeLocalRange] Створюємо локальний об'єкт:\n";
    FlightRange local(2450, "Route_Kyiv_London");
    cout << "  [makeLocalRange] Повертаємо локальний об'єкт за значенням:\n";
    return local;
}

int main() {
    // std::move() сам нічого не переміщує — це лише приведення типу до r-value посилання
    // (T&&), а реальне перенесення ресурсів виконують конструктор або оператор присвоювання
    // переміщенням, які обрані для цього r-value.
    // Після переміщення не слід розраховувати на старе значення об'єкта-джерела, бо його
    // ресурси вже передано іншому об'єкту, а сам об'єкт залишається у валідному, але
    // невизначеному/«спустошеному» стані (наприклад, з nullptr замість буфера).

    // ПОМИЛКА КОМПІЛЯЦІЇ (а): r-value посилання не можна ініціалізувати l-value:
    // FlightRange sampleInit(900, "Sample");
    // FlightRange&& badRvalRef = sampleInit; // error: cannot bind rvalue reference of type 'FlightRange&&' to lvalue of type 'FlightRange'

    // ПОМИЛКА КОМПІЛЯЦІЇ (б): неконстантне l-value посилання не можна прив'язати до тимчасового об'єкта (r-value):
    // FlightRange& badLvalRef = FlightRange(3); // error: cannot bind non-const lvalue reference of type 'FlightRange&' to an rvalue of type 'FlightRange'

    cout << "=== 1. Створення об'єктів та виклики probe ===\n";
    FlightRange a(1200, "Route_A");
    probe(a);
    probe(FlightRange(750, "Temp_Route"));
    probe(std::move(a));

    cout << "\n=== 2. Окремий рядок std::move(a); (a не змінюється сам по собі) ===\n";
    cout << "До std::move(a);:\n";
    a.printInfo();
    std::move(a);
    cout << "Після окремого рядка std::move(a);:\n";
    a.printInfo();

    cout << "\n=== 3. FlightRange b = std::move(a); (адреси і вміст до та після) ===\n";
    FlightRange b(400, "Route_B");
    cout << "До переміщення:\n";
    a.printInfo();
    b.printInfo();
    FlightRange movedB = std::move(a);
    cout << "Після FlightRange movedB = std::move(a);:\n";
    a.printInfo();
    movedB.printInfo();

    cout << "\n=== 4. c = std::move(b); та c = FlightRange(3); ===\n";
    FlightRange c(600, "Route_C");
    cout << "До c = std::move(b):\n";
    c.printInfo();
    b.printInfo();
    c = std::move(b);
    cout << "Після c = std::move(b):\n";
    c.printInfo();
    b.printInfo();

    cout << "До c = FlightRange(3):\n";
    c.printInfo();
    c = FlightRange(3);
    cout << "Після c = FlightRange(3):\n";
    c.printInfo();

    cout << "\n=== 5. Повторне використання об'єкта після переміщення: a = FlightRange(2); ===\n";
    cout << "До a = FlightRange(2):\n";
    a.printInfo();
    a = FlightRange(2);
    cout << "Після a = FlightRange(2):\n";
    a.printInfo();

    cout << "\n=== 6. Функція, що повертає локальний об'єкт за значенням ===\n";
    FlightRange returnedObj = makeLocalRange();
    returnedObj.printInfo();

    cout << "\n=== 7. std::vector<FlightRange> з reserve() та push_back(x) / push_back(std::move(x)) ===\n";
    vector<FlightRange> routes;
    routes.reserve(2);
    FlightRange x(1800, "Route_X");
    cout << "До push_back(x):\n";
    x.printInfo();
    routes.push_back(x);
    cout << "Після push_back(x):\n";
    x.printInfo();

    cout << "До push_back(std::move(x)):\n";
    x.printInfo();
    routes.push_back(std::move(x));
    cout << "Після push_back(std::move(x)):\n";
    x.printInfo();

    cout << "\n=== Завершення main() (знищення об'єктів) ===\n";
    return 0;
}
