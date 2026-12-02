#include <iostream>
#include <string>

using namespace std;

class Plane {
public:
    // Вкладений enum усередині класу
    enum Status { Ready, InFlight, Maintenance };

    // Вкладений клас: приймає const-посилання на Plane і читає його закриті члени.
    // Доступ є, бо вкладений клас має право доступу до членів класу-оболонки,
    // але власного вказівника *this зовнішнього Plane він не має, бо існує окремо.
    class Inspector {
    public:
        void showFuel(const Plane& p) const {
            cout << "  [Inspector] " << p.model_ << " -> fuel: " << p.fuel_ << " L\n";
        }
    };

    Plane(const string& model, double speed, int fuel, Status st = Ready)
        : model_(model), speed_(speed), fuel_(fuel), status_(st) {
        cout << "  + Створено об'єкт: " << model_ << "\n";
    }

    ~Plane() {
        cout << "  - Знищено об'єкт: " << model_ << "\n";
    }

    // Дружня функція для прикладу friend
    friend void addFuelFriend(Plane& p, int extra);

    void printDetails() const {
        cout << "  Модель: " << model_ << ", швидкість: " << speed_
             << ", паливо: " << fuel_ << ", статус: " << status_ << "\n";
    }

private:
    using SecretCode = int; // Приватний вкладений тип

    string model_;
    double speed_;
    int fuel_;
    Status status_;
    SecretCode code_ = 777;
};

void addFuelFriend(Plane& p, int extra) {
    p.fuel_ += extra;
}

// а) Функція повертає анонімний об'єкт класу
Plane makeTempPlane() {
    return Plane("Cessna 172", 300, 210, Plane::Ready);
}

// б) Функція приймає const Plane&
void showSpeed(const Plane& p) {
    p.printDetails();
}

// Допоміжна функція для коментаря про помилку r-value -> Plane&
void mutatePlane(Plane& p) {
    p.speed_ = 500; // лише для ілюстрації помилки в коментарі
}

// г) Приклад з фундаментальним типом
void printResult(int x) {
    cout << "  Результат фундаментального типу: " << x << "\n";
}

int main() {
    // ПОМИЛКА КОМПІЛЯЦІЇ (а): анонімний об'єкт — це r-value, його не можна передати в неконстантне Plane&
    // mutatePlane(Plane("Temp", 200, 100));

    // ПОМИЛКА КОМПІЛЯЦІЇ (б): звернення ззовні до приватного вкладеного типу
    // Plane::SecretCode c = 1;

    // Анонімний об'єкт доречний для одноразової дії без потреби зберігати змінну далі в коді.
    // Вкладений enum тримаємо всередині класу, щоб не засмічувати глобальну область видимості.

    Plane p1("Boeing 747", 950, 180000, Plane::Ready);
    Plane::Inspector insp;

    cout << "До змін:\n";
    p1.printDetails();
    insp.showFuel(p1);

    // Дружня функція обрана, щоб змінити закрите поле палива без зайвого публічного сетера
    addFuelFriend(p1, 5000);
    cout << "Після дозаправки:\n";
    p1.printDetails();

    // (а) Повернення анонімного об'єкта з функції (знищується в кінці цього ж рядка)
    cout << "\n[а] Повернення анонімного об'єкта:\n";
    cout << "  Модель тимчасового літака: " << makeTempPlane().getModel() << "\n"; // якщо є getModel(), або одразу метод:

    // (в) Виклик методу безпосередньо на анонімному об'єкті
    cout << "\n[в] Виклик методу на анонімному об'єкті:\n";
    Plane("F-22", 2400, 8200, Plane::InFlight).printDetails();

    // (б) Передача анонімного об'єкта у функцію з параметром const Plane&
    cout << "\n[б] Передача анонімного об'єкта в const Plane&:\n";
    showSpeed(Plane("An-225", 850, 300000, Plane::Maintenance));

    // (г) Виклик з фундаментальним типом
    cout << "\n[г] Фундаментальний тип:\n";
    printResult(4 + 2);

    return 0;
}
