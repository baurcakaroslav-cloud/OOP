#include <iostream>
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
        if (label == nullptr || label[0] == '\0') {
            throw invalid_argument("Label cannot be nullptr or empty.");
        }
        allocateAndCopyLabel(label);
        ++liveObjects_;
        cout << "  [+] Конструктор(int, label): створено \"" << label_
             << "\" (val=" << value_ << ", addr=" << static_cast<const void*>(label_)
             << ", живих: " << liveObjects_ << ", блоків: " << aliveBlocks << ")\n";
    }

    explicit FlightRange(double) = delete;

    // 1. Конструктор копіювання (глибоке копіювання)
    FlightRange(const FlightRange& other)
        : value_(other.value_),
          label_(nullptr) {
        const char* src = (other.label_ != nullptr && other.label_[0] != '\0')
                              ? other.label_
                              : "переміщено";
        allocateAndCopyLabel(src);
        ++liveObjects_;
        cout << "  [~] Конструктор копіювання: створено \"" << label_
             << "\" (val=" << value_ << ", addr=" << static_cast<const void*>(label_)
             << ", живих: " << liveObjects_ << ", блоків: " << aliveBlocks << ")\n";
    }

    // 2. Оператор присвоювання копіюванням
    FlightRange& operator=(const FlightRange& other) {
        cout << "  [=] Оператор присвоювання копіюванням для \""
             << (label_ ? label_ : "moved/null") << "\" <- \""
             << (other.label_ ? other.label_ : "moved/null") << "\"\n";
        if (this == &other) {
            cout << "      (самоприсвоювання виявлено — стан збережено)\n";
            return *this;
        }
        const char* src = (other.label_ != nullptr && other.label_[0] != '\0')
                              ? other.label_
                              : "переміщено";
        size_t len = strlen(src);
        char* newBuf = new char[len + 1];
        ++aliveBlocks;
        memcpy(newBuf, src, len + 1);

        releaseLabelBuffer();
        label_ = newBuf;
        value_ = other.value_;
        return *this;
    }

    // 3. Конструктор переміщення
    FlightRange(FlightRange&& other) noexcept
        : value_(other.value_),
          label_(other.label_) {
        other.label_ = nullptr;
        other.value_ = 0;
        ++liveObjects_;
        cout << "  [>>] Конструктор переміщення: забрано \""
             << (label_ ? label_ : "null") << "\" (val=" << value_
             << ", addr=" << static_cast<const void*>(label_)
             << ", живих: " << liveObjects_ << ", блоків: " << aliveBlocks << ")\n";
    }

    // 4. Оператор присвоювання переміщенням
    FlightRange& operator=(FlightRange&& other) noexcept {
        cout << "  [>>=] Оператор присвоювання переміщенням для \""
             << (label_ ? label_ : "moved/null") << "\" <- \""
             << (other.label_ ? other.label_ : "moved/null") << "\"\n";
        if (this == &other) {
            cout << "      (самоприсвоювання виявлено — стан збережено)\n";
            return *this;
        }
        releaseLabelBuffer();
        label_ = other.label_;
        value_ = other.value_;

        other.label_ = nullptr;
        other.value_ = 0;
        return *this;
    }

    // 5. Деструктор
    ~FlightRange() {
        cout << "  [-] Деструктор: знищується \"" << (label_ ? label_ : "moved/null")
             << "\", addr=" << static_cast<const void*>(label_) << "\n";
        releaseLabelBuffer();
        --liveObjects_;
        cout << "      (залишилось живих об'єктів: " << liveObjects_
             << ", активних блоків: " << aliveBlocks << ")\n";
    }

    // Доступ до символу підпису з перевіркою меж та стану після переміщення
    char& at(int index) {
        if (label_ == nullptr) {
            throw out_of_range("Cannot access character: object was moved (label is nullptr).");
        }
        size_t len = strlen(label_);
        if (index < 0 || static_cast<size_t>(index) >= len) {
            throw out_of_range("Index out of range in at(int).");
        }
        return label_[index];
    }

    const char& at(int index) const {
        if (label_ == nullptr) {
            throw out_of_range("Cannot access character: object was moved (label is nullptr).");
        }
        size_t len = strlen(label_);
        if (index < 0 || static_cast<size_t>(index) >= len) {
            throw out_of_range("Index out of range in const at(int) const.");
        }
        return label_[index];
    }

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
    static int getAliveBlocks() { return aliveBlocks; }
    static int getLiveObjects() { return liveObjects_; }

private:
    static int aliveBlocks;
    static int liveObjects_;

    int value_;
    char* label_;

    void allocateAndCopyLabel(const char* src) {
        size_t len = strlen(src);
        label_ = new char[len + 1];
        ++aliveBlocks;
        memcpy(label_, src, len + 1);
    }

    void releaseLabelBuffer() noexcept {
        if (label_ != nullptr) {
            delete[] label_;
            label_ = nullptr;
            --aliveBlocks;
        }
    }
};

int FlightRange::aliveBlocks = 0;
int FlightRange::liveObjects_ = 0;

void throwWithLocalObject() {
    cout << "  [throwWithLocalObject] Створюємо локальний об'єкт перед винятком:\n";
    FlightRange tempGuard(950, "StackGuardRoute");
    cout << "  [throwWithLocalObject] Генеруємо виняток runtime_error...\n";
    throw runtime_error("Simulated telemetry failure during flight check.");
}

int main() {
    // RAII надійніше за пару new/delete у коді функції, бо деструктори автоматично викликаються
    // під час виходу з області видимості та розкручування стеку при винятках, унеможливлюючи
    // витоки пам'яті навіть за аварійного переривання виконання.
    // Кожна з п'яти функцій потрібна для безпечного володіння динамічним буфером label_:
    // деструктор звільняє пам'ять, конструктор копіювання і оператор присвоювання копіюванням
    // роблять глибоку копію та запобігають double free, а конструктор і оператор присвоювання
    // переміщенням переносять володіння без зайвих алокацій.
    // У std::unique_ptr ідея RAII реалізована через володіння вказівником у деструкторі; його можна
    // переміщувати (щоб передати єдине право власності), але не копіювати, бо копія порушила б
    // унікальність володіння та спричинила б подвійне звільнення ресурсу.

    // ПОМИЛКА КОМПІЛЯЦІЇ (а): неявна конвертація заборонена через explicit:
    // FlightRange f = 5; // error: conversion from 'int' to non-scalar type 'FlightRange' requested

    // ПОМИЛКА КОМПІЛЯЦІЇ (б): константна версія at() повертає const char&, тому запис заборонений:
    // const FlightRange k(3);
    // k.at(0) = 'x'; // error: assignment of read-only location 'k.FlightRange::at(0)'

    {
        cout << "=== 1. Створення кількох об'єктів та зворотний порядок їх знищення ===\n";
        FlightRange r1(1100, "Route_Kyiv_Prague");
        FlightRange r2(1600, "Route_Kyiv_Rome");
        r1.printInfo();
        r2.printInfo();

        cout << "\n=== 2. Спроба створити об'єкт із порожнім підписом (try/catch) ===\n";
        try {
            FlightRange badEmpty(500, "");
            badEmpty.printInfo();
        } catch (const invalid_argument& ex) {
            cout << "  [!] Перехоплено invalid_argument: " << ex.what() << "\n";
        }

        cout << "\n=== 3. Функція з локальним об'єктом та винятком (розкручування стеку) ===\n";
        try {
            throwWithLocalObject();
        } catch (const runtime_error& ex) {
            cout << "  [!] Перехоплено runtime_error після розкручування стеку: " << ex.what() << "\n";
        }

        cout << "\n=== 4. Доступ через at(int) та виняток при виході за межі / після переміщення ===\n";
        const FlightRange& constR1 = r1;
        cout << "  r1.at(0) до зміни: " << r1.at(0) << ", constR1.at(6): " << constR1.at(6) << "\n";
        r1.at(0) = 'R';
        cout << "  r1.at(0) після зміни: " << r1.at(0) << "\n";
        try {
            cout << r1.at(999) << "\n";
        } catch (const out_of_range& ex) {
            cout << "  [!] Перехоплено out_of_range (індекс): " << ex.what() << "\n";
        }

        cout << "\n=== 5. Самоприсвоювання a = a; та a = std::move(a); ===\n";
        a_self_test:
        FlightRange a(1350, "Route_SelfCheck");
        a = a;
        a = std::move(a);
        a.printInfo();
        try {
            cout << a.at(0) << "\n";
        } catch (const out_of_range& ex) {
            cout << "  [!] Перехоплено out_of_range для переміщеного об'єкта: " << ex.what() << "\n";
        }
        (void)&&a_self_test;

        cout << "\n=== 6. Повний життєвий цикл одного об'єкта ===\n";
        FlightRange lifeObj(800, "InitialRoute");
        lifeObj.printInfo();

        FlightRange copiedLife = lifeObj; // копіювання
        copiedLife.printInfo();

        FlightRange movedLife = std::move(copiedLife); // переміщення
        copiedLife.printInfo();
        movedLife.printInfo();

        lifeObj = FlightRange(2100, "UpdatedRoute"); // присвоювання нового значення
        lifeObj.printInfo();

        cout << "\n--- Вихід із внутрішнього блоку { } ---\n";
    }

    cout << "\nПісля виходу з блоку { }: aliveBlocks = " << FlightRange::getAliveBlocks() << "\n";
    return 0;
}
