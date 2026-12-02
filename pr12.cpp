#include <iostream>
#include <cstring>
#include <stdexcept>
#include <utility>

using namespace std;

// Допоміжний клас для демонстрації поверхневого копіювання
class ShallowLabel {
public:
    char* label;

    explicit ShallowLabel(const char* text) {
        size_t len = strlen(text);
        label = new char[len + 1];
        memcpy(label, text, len + 1);
        cout << "  [ShallowLabel] створено \"" << label
             << "\", addr=" << static_cast<const void*>(label) << "\n";
    }

    void setChar(size_t index, char ch) {
        if (label != nullptr && index < strlen(label)) {
            label[index] = ch;
        }
    }

    void release() {
        if (label != nullptr) {
            cout << "  [ShallowLabel::release] звільнено addr="
                 << static_cast<const void*>(label) << "\n";
            delete[] label;
            label = nullptr;
        }
    }
};

// Допоміжний клас із забороненим копіюванням та присвоюванням (= delete)
class Token {
public:
    explicit Token(int id) : id_(id) {
        cout << "  [Token] створено id=" << id_ << "\n";
    }

    Token(const Token&) = delete;
    Token& operator=(const Token&) = delete;

    ~Token() {
        cout << "  [Token] знищено id=" << id_ << "\n";
    }

    int getId() const { return id_; }

private:
    int id_;
};

// Основний клас предметної області (авіація: запас дальності польоту з динамічним підписом)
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

    FlightRange(int value, double reserveFactor, const char* label)
        : value_(static_cast<int>(value * reserveFactor)),
          label_(nullptr) {
        if (value < 0 || reserveFactor <= 0.0) {
            throw invalid_argument("Invalid flight range parameters.");
        }
        copyLabel(label != nullptr ? label : "без назви");
        ++liveObjects_;
        cout << "  [+] Конструктор(int, factor, label): створено \"" << label_
             << "\" (val=" << value_ << ", addr=" << static_cast<const void*>(label_)
             << ", живих: " << liveObjects_ << ")\n";
    }

    // Заборона створення об'єкта з double через = delete
    explicit FlightRange(double) = delete;

    // Глибоке копіювання: виділяє власну пам'ять і копіює рядок підпису
    FlightRange(const FlightRange& other)
        : value_(other.value_),
          label_(nullptr) {
        copyLabel(other.label_);
        ++liveObjects_;
        cout << "  [~] Конструктор копіювання (глибоке): створено \"" << label_
             << "\" (val=" << value_ << ", addr=" << static_cast<const void*>(label_)
             << ", живих: " << liveObjects_ << ")\n";
    }

    // Оператор присвоювання копіюванням із перевіркою самоприсвоювання та звільненням старої пам'яті
    FlightRange& operator=(const FlightRange& other) {
        cout << "  [=] Оператор присвоювання викликано для \"" << label_
             << "\" <- \"" << other.label_ << "\"\n";
        if (this == &other) {
            cout << "      (самоприсвоювання виявлено — стан збережено без змін)\n";
            return *this;
        }
        size_t len = strlen(other.label_);
        char* newLabel = new char[len + 1];
        memcpy(newLabel, other.label_, len + 1);

        delete[] label_;
        label_ = newLabel;
        value_ = other.value_;
        return *this;
    }

    ~FlightRange() {
        cout << "  [-] Деструктор: знищується \"" << (label_ ? label_ : "null")
             << "\", addr=" << static_cast<const void*>(label_) << "\n";
        delete[] label_;
        label_ = nullptr;
        --liveObjects_;
        cout << "      (залишилось живих об'єктів: " << liveObjects_ << ")\n";
    }

    void setLabel(const char* newLabel) {
        const char* safeText = (newLabel != nullptr) ? newLabel : "без назви";
        size_t len = strlen(safeText);
        char* newBuf = new char[len + 1];
        memcpy(newBuf, safeText, len + 1);
        delete[] label_;
        label_ = newBuf;
    }

    void printInfo() const {
        cout << "  [FlightRange] value=" << value_
             << ", label=\"" << (label_ ? label_ : "null") << "\""
             << ", addr=" << static_cast<const void*>(label_) << "\n";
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

void passByValue(FlightRange copyObj) {
    cout << "    Всередині passByValue (за значенням): ";
    copyObj.printInfo();
}

void passByConstRef(const FlightRange& refObj) {
    cout << "    Всередині passByConstRef (за const&): ";
    refObj.printInfo();
}

int main() {
    // Якби ShallowLabel звільняв пам'ять у деструкторі, то при копіюванні за замовчуванням обидва
    // об'єкти вказували б на одну ділянку пам'яті, і при руйнуванні обох відбулося б подвійне
    // звільнення пам'яті (double free / undefined behavior).
    // Ключове слово explicit забороняє лише неявні конвертації, залишаючи явні виклики доступними,
    // тоді як = delete повністю видаляє функцію/конструктор із набору перевантажень, забороняючи
    // виклик навіть явно.

    // ПОМИЛКА КОМПІЛЯЦІЇ (а): неявна конвертація заборонена через explicit:
    // FlightRange f = 5; // error: conversion from 'int' to non-scalar type 'FlightRange' requested

    // ПОМИЛКА КОМПІЛЯЦІЇ (б): вибрано видалений конструктор (= delete):
    // FlightRange f(3.5); // error: use of deleted function 'FlightRange::FlightRange(double)'

    // ПОМИЛКА КОМПІЛЯЦІЇ (в): копіювання видалене (= delete):
    // Token t1(101);
    // Token t2 = t1; // error: use of deleted function 'Token::Token(const Token&)'

    cout << "=== 1. Поверхневе копіювання ShallowLabel ===\n";
    ShallowLabel sOrig("Boeing737");
    ShallowLabel sCopy = sOrig; // поверхневе копіювання вказівника за замовчуванням
    cout << "  Адреса sOrig.label: " << static_cast<const void*>(sOrig.label) << " (\"" << sOrig.label << "\")\n";
    cout << "  Адреса sCopy.label: " << static_cast<const void*>(sCopy.label) << " (\"" << sCopy.label << "\")\n";
    sCopy.setChar(6, '8');
    cout << "  Після sCopy.setChar(6, '8'): sOrig=\"" << sOrig.label << "\", sCopy=\"" << sCopy.label << "\"\n";
    sOrig.release(); // ручне одноразове звільнення, щоб уникнути double free

    cout << "\n=== 2. Глибоке копіювання FlightRange ===\n";
    FlightRange a(1200, "Route_Kyiv_Lviv");
    FlightRange b = a; // конструктор копіювання (глибоке копіювання)
    cout << "  До зміни підпису копії:\n";
    a.printInfo();
    b.printInfo();
    b.setLabel("Route_Kyiv_Odesa");
    cout << "  Після b.setLabel(\"Route_Kyiv_Odesa\"):\n";
    a.printInfo();
    b.printInfo();

    cout << "\n=== 3. Різниця між FlightRange c = a; та c = a; і самоприсвоювання a = a; ===\n";
    FlightRange c = a; // ініціалізація -> конструктор копіювання
    c.setLabel("Temp_Route");
    cout << "  Перед присвоюванням c = a:\n";
    c.printInfo();
    c = a; // присвоювання вже існуючому об'єкту -> оператор присвоювання
    cout << "  Після c = a:\n";
    c.printInfo();
    a = a; // самоприсвоювання
    cout << "  Після самоприсвоювання a = a:\n";
    a.printInfo();

    cout << "\n=== 4. Передача за значенням vs за const FlightRange& ===\n";
    cout << "  Виклик passByValue(a):\n";
    passByValue(a);
    cout << "  Виклик passByConstRef(a):\n";
    passByConstRef(a);

    cout << "\n=== 5. Рядок FlightRange d(FlightRange(3)); та перевірка елізії ===\n";
    FlightRange d(FlightRange(3));
    d.printInfo();

    cout << "\n=== 6. Перевірка Token із забороненим копіюванням ===\n";
    Token t(42);
    cout << "  Створено Token з id=" << t.getId() << "\n";

    cout << "\n=== Завершення main() ===\n";
    return 0;
}
