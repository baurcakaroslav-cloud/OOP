#include <iostream>
#include <algorithm>
#include <stdexcept>
#include <string>

using namespace std;

// Функтор для підрахунку показників висоти/значень, що перевищують поріг
class ThresholdCounter {
public:
    explicit ThresholdCounter(int threshold)
        : threshold_(threshold), matchedCount_(0) {}

    bool operator()(int value) {
        if (value > threshold_) {
            ++matchedCount_;
            return true;
        }
        return false;
    }

    int getThreshold() const { return threshold_; }
    int getMatchedCount() const { return matchedCount_; }

private:
    int threshold_;
    int matchedCount_;
};

// Клас із динамічною пам'яттю та курсором (авіаційна телеметрія висот / паливних етапів)
class FlightTelemetryArray {
public:
    // Оператор [] та () обов'язково перевантажуються методами класу, а не дружніми функціями,
    // оскільки стандарт C++ забороняє перевантаження operator[], operator(), operator= та
    // операторів приведення типу як вільних/дружніх функцій.
    // Оператор [] має два варіанти (const і не-const), щоб неконстантний об'єкт дозволяв
    // змінювати елементи (a[i] = val), а константний об'єкт гарантував незмінність даних
    // і повертав const-посилання на елемент.

    FlightTelemetryArray(const string& label, size_t size, int initialValue = 0)
        : label_(label),
          size_(size),
          cursor_(0),
          data_(nullptr) {
        if (size_ == 0) {
            throw invalid_argument("Array size must be greater than zero.");
        }
        data_ = new int[size_];
        for (size_t i = 0; i < size_; ++i) {
            data_[i] = initialValue + static_cast<int>(i) * 100;
        }
        ++liveObjects_;
        cout << "  [+] Конструктор: створено \"" << label_
             << "\" (size=" << size_ << ", живих об'єктів: " << liveObjects_ << ")\n";
    }

    FlightTelemetryArray(const FlightTelemetryArray& other)
        : label_(other.label_ + "_copy"),
          size_(other.size_),
          cursor_(other.cursor_),
          data_(new int[other.size_]) {
        for (size_t i = 0; i < size_; ++i) {
            data_[i] = other.data_[i];
        }
        ++liveObjects_;
        cout << "  [~] Конструктор копіювання: створено \"" << label_
             << "\" (живих об'єктів: " << liveObjects_ << ")\n";
    }

    FlightTelemetryArray& operator=(const FlightTelemetryArray& other) {
        if (this == &other) {
            return *this;
        }
        int* newData = new int[other.size_];
        for (size_t i = 0; i < other.size_; ++i) {
            newData[i] = other.data_[i];
        }
        delete[] data_;
        data_ = newData;
        size_ = other.size_;
        cursor_ = other.cursor_;
        label_ = other.label_ + "_assigned";
        cout << "  [=] Оператор присвоювання: оновлено \"" << label_
             << "\" (живих об'єктів: " << liveObjects_ << ")\n";
        return *this;
    }

    ~FlightTelemetryArray() {
        delete[] data_;
        data_ = nullptr;
        --liveObjects_;
        cout << "  [-] Деструктор: знищено \"" << label_
             << "\" (живих об'єктів: " << liveObjects_ << ")\n";
    }

    // а) Префіксний ++ та --: зсувають курсор у межах масиву та повертають *this
    FlightTelemetryArray& operator++() {
        if (cursor_ + 1 >= size_) {
            throw out_of_range("Cursor cannot move past the last element.");
        }
        ++cursor_;
        return *this;
    }

    FlightTelemetryArray& operator--() {
        if (cursor_ == 0) {
            throw out_of_range("Cursor cannot move before the first element.");
        }
        --cursor_;
        return *this;
    }

    // б) Постфіксний ++ та --: повертають копію старого стану, спираючись на префіксні версії
    FlightTelemetryArray operator++(int) {
        FlightTelemetryArray oldState(*this);
        ++(*this);
        return oldState;
    }

    FlightTelemetryArray operator--(int) {
        FlightTelemetryArray oldState(*this);
        --(*this);
        return oldState;
    }

    // в) та г) Оператор [] для читання й запису з перевіркою виходу за межі
    int& operator[](size_t index) {
        if (index >= size_) {
            throw out_of_range("Index out of range in non-const operator[].");
        }
        return data_[index];
    }

    const int& operator[](size_t index) const {
        if (index >= size_) {
            throw out_of_range("Index out of range in const operator[].");
        }
        return data_[index];
    }

    // д) Оператор () з одним аргументом для доступу до елемента за посиланням
    int& operator()(size_t index) {
        if (index >= size_) {
            throw out_of_range("Index out of range in operator().");
        }
        return data_[index];
    }

    const int& operator()(size_t index) const {
        if (index >= size_) {
            throw out_of_range("Index out of range in const operator().");
        }
        return data_[index];
    }

    size_t getSize() const { return size_; }
    size_t getCursor() const { return cursor_; }
    int getCurrentValue() const { return data_[cursor_]; }

    void print(const string& title) const {
        cout << "  " << title << " [" << label_ << ", cursor=" << cursor_
             << ", поточне=" << data_[cursor_] << "]: ";
        for (size_t i = 0; i < size_; ++i) {
            cout << data_[i];
            if (i + 1 < size_) {
                cout << ", ";
            }
        }
        cout << "\n";
    }

private:
    static int liveObjects_;

    string label_;
    size_t size_;
    size_t cursor_;
    int* data_;
};

int FlightTelemetryArray::liveObjects_ = 0;

// ПОМИЛКА КОМПІЛЯЦІЇ / НЕКОРЕКТНА ПОВЕДІНКА (а):
// Виклик неконстантної версії operator[] на const-об'єкті (якби const-версії не існувало):
// void tryModifyConst(const FlightTelemetryArray& cArr) { cArr[0] = 999; } // error: binding reference of type 'int&' to 'const int' discards qualifiers

// НЕКОРЕКТНА ПОВЕДІНКА (б): повернення з постфіксного operator++ посилання на локальну змінну:
// FlightTelemetryArray& badPostfixReturn(FlightTelemetryArray& arr) {
//     FlightTelemetryArray temp(arr); // локальний об'єкт буде знищено при виході з функції -> висяче посилання!
//     ++arr;
//     return temp;
// }

int main() {
    // Перевантаження operator() дозволяє функтору зберігати стан (наприклад, threshold_ і лічильник
    // matchedCount_) між викликами у власних полях об'єкта, на відміну від звичайної функції,
    // яка не зберігає стан між викликами без static-змінних або глобальних даних.
    // Оператор [] повертає посилання, а не копію елемента, щоб можна було змінювати елемент
    // безпосередньо у масиві (arr[i] = ...) та уникати зайвого копіювання даних під час читання.

    FlightTelemetryArray arr("Altitudes", 4, 1000);
    arr.print("Початковий стан");

    cout << "\n--- [в] Читання і запис через operator[] та const-об'єкт ---\n";
    cout << "arr[1] до зміни: " << arr[1] << "\n";
    arr[1] = 1550;
    cout << "arr[1] після запису arr[1] = 1550: " << arr[1] << "\n";
    const FlightTelemetryArray& constRef = arr;
    cout << "Читання через const-посилання constRef[2]: " << constRef[2] << "\n";

    cout << "\n--- [д] Доступ через operator()(index) ---\n";
    cout << "До зміни arr(2): " << arr(2) << "\n";
    arr(2) = 2200;
    cout << "Після arr(2) = 2200: " << arr(2) << "\n";

    cout << "\n--- [а, б] Префіксний ++arr та постфіксний arr++ (і --) ---\n";
    cout << "До ++arr (cursor=" << arr.getCursor() << ", значення=" << arr.getCurrentValue() << "):\n";
    FlightTelemetryArray& preRef = ++arr;
    cout << "Після ++arr (cursor=" << preRef.getCursor() << ", значення=" << preRef.getCurrentValue() << "):\n";

    cout << "До arr++ (cursor=" << arr.getCursor() << ", значення=" << arr.getCurrentValue() << "):\n";
    FlightTelemetryArray postOld = arr++;
    cout << "Повернена копія старого стану з arr++ (cursor=" << postOld.getCursor()
         << ", значення=" << postOld.getCurrentValue() << ")\n";
    cout << "Стан arr після arr++ (cursor=" << arr.getCursor()
         << ", значення=" << arr.getCurrentValue() << ")\n";

    --arr;
    cout << "Після --arr (cursor=" << arr.getCursor() << ", значення=" << arr.getCurrentValue() << ")\n";

    cout << "\n--- [е] Функтор ThresholdCounter у std::count_if ---\n";
    ThresholdCounter counter(1300);
    int matched = count_if(&arr[0], &arr[0] + arr.getSize(), counter);
    cout << "Кількість елементів > " << counter.getThreshold() << ": " << matched << "\n";

    cout << "\n--- [г] Перевірка виходу за межі arr[100] через try/catch ---\n";
    try {
        cout << arr[100] << "\n";
    } catch (const out_of_range& ex) {
        cout << "Спіймано виняток out_of_range: " << ex.what() << "\n";
    }

    cout << "\n--- Завершення main() ---\n";
    return 0;
}
