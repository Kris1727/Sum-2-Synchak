// ============================================================================
//  САМОСТІЙНА РОБОТА — ТЕМА 2 (Основні принципи ООП та використання C++)
//  Виконала: Синчак Христина
// ============================================================================

#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <iomanip>
#include <algorithm>

#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;

void zagolovok(const string& text) {
    cout << "\n==================================================================\n";
    cout << text << "\n";
    cout << "==================================================================\n";
}

// ############################################################################
//                                   ТЕМА 2
// ############################################################################

// ----------------------------------------------------------------------------
// ТЕМА 2. ПРАКТИЧНЕ ЗАВДАННЯ 1
// Спроєктуйте клас Student з полями, методами, конструктором за замовчуванням
// і конструктором з параметрами. Поясніть, які члени класу мають бути private.
// ----------------------------------------------------------------------------
namespace t2_z1 {

class Student {
private:                       // усі дані — приватні (інкапсуляція)
    string name;
    int    course;
    double avgGrade;           // середній бал за 100-бальною шкалою

public:
    // конструктор за замовчуванням
    Student() : name("Не вказано"), course(1), avgGrade(0.0) {}

    // конструктор з параметрами
    Student(const string& n, int c, double g) : name(n), course(1), avgGrade(0.0) {
        setCourse(c);          // використовуємо сеттери, щоб працювала перевірка
        setAvgGrade(g);
    }

    // геттери
    string getName() const     { return name; }
    int    getCourse() const   { return course; }
    double getAvgGrade() const { return avgGrade; }

    // сеттери з перевіркою коректності (клас сам контролює свій стан)
    void setCourse(int c)      { if (c >= 1 && c <= 6) course = c; }
    void setAvgGrade(double g) { if (g >= 0.0 && g <= 100.0) avgGrade = g; }

    // поведінка
    bool hasScholarship() const { return avgGrade >= 82.0; }

    void print() const {
        cout << "Студент: " << name << ", курс " << course
             << ", середній бал " << avgGrade
             << (hasScholarship() ? ", має стипендію" : ", без стипендії") << endl;
    }
};

void run() {
    zagolovok("ТЕМА 2, ЗАВДАННЯ 1 — клас Student");
    Student s1;                                   // конструктор за замовчуванням
    Student s2("Іваненко Олег", 2, 91.5);         // конструктор з параметрами
    Student s3("Петренко Ірина", 3, 74.0);
    s1.print();
    s2.print();
    s3.print();
    s3.setAvgGrade(150);                          // некоректне значення — буде проігноровано
    s3.setAvgGrade(88);                           // коректне — змінюється
    s3.print();
    // s2.avgGrade = 5;   // ПОМИЛКА КОМПІЛЯЦІЇ: поле private
}
} // namespace t2_z1

// ----------------------------------------------------------------------------
// ТЕМА 2. ПРАКТИЧНЕ ЗАВДАННЯ 2
// Розробіть навчальну модель класу Tovar. Вкажіть атрибути, методи та приклад
// створення двох об’єктів.
// ----------------------------------------------------------------------------
namespace t2_z2 {

class Tovar {
private:
    int    kod;
    string nazva;
    double cina;
    int    kilkist;            // залишок на складі

public:
    Tovar(int k, const string& n, double c, int q)
        : kod(k), nazva(n), cina(c), kilkist(q) {}

    int    getKod() const     { return kod; }
    string getNazva() const   { return nazva; }
    double getCina() const    { return cina; }
    int    getKilkist() const { return kilkist; }

    void zminytyCinu(double nova) { if (nova > 0) cina = nova; }

    bool prodaty(int n) {                  // продаж зменшує залишок
        if (n <= 0 || n > kilkist) return false;
        kilkist -= n;
        return true;
    }
    void popovnyty(int n) { if (n > 0) kilkist += n; }

    double vartistZalyshku() const { return cina * kilkist; }

    void print() const {
        cout << "[" << kod << "] " << nazva << ", ціна " << cina
             << " грн, залишок " << kilkist << " шт." << endl;
    }
};

void run() {
    zagolovok("ТЕМА 2, ЗАВДАННЯ 2 — клас Tovar");
    Tovar t1(101, "Ноутбук", 25000.0, 5);
    Tovar t2(102, "Миша", 450.0, 40);
    t1.print();
    t2.print();
    cout << "Продаж 2 ноутбуків: " << (t1.prodaty(2) ? "успішно" : "недостатньо товару") << endl;
    cout << "Продаж 100 мишей:   " << (t2.prodaty(100) ? "успішно" : "недостатньо товару") << endl;
    t2.zminytyCinu(499.0);
    t1.print();
    t2.print();
    cout << "Вартість залишку ноутбуків: " << t1.vartistZalyshku() << " грн" << endl;
}
} // namespace t2_z2

// ----------------------------------------------------------------------------
// ТЕМА 2. ПРАКТИЧНЕ ЗАВДАННЯ 4
// Напишіть фрагмент C++-коду з класом Prylad, який містить метод виведення
// опису та метод обчислення певного показника.
// ----------------------------------------------------------------------------
namespace t2_z4 {

class Prylad {
private:
    string nazva;
    double potuzhnistVt;       // потужність, Вт
    double hodynNaDobu;        // середній час роботи на добу

public:
    Prylad(const string& n, double p, double h)
        : nazva(n), potuzhnistVt(p), hodynNaDobu(h) {}

    // метод виведення опису
    void opys() const {
        cout << "Прилад \"" << nazva << "\": " << potuzhnistVt << " Вт, "
             << hodynNaDobu << " год/добу" << endl;
    }

    // метод обчислення показника: споживання електроенергії за місяць (кВт·год)
    double spozhyvannyaZaMisyac() const {
        return potuzhnistVt * hodynNaDobu * 30.0 / 1000.0;
    }

    // ще один показник: вартість за заданим тарифом (грн/кВт·год)
    double vartist(double tarif) const { return spozhyvannyaZaMisyac() * tarif; }
};

void run() {
    zagolovok("ТЕМА 2, ЗАВДАННЯ 4 — клас Prylad");
    Prylad chainyk("Електрочайник", 2000, 0.5);
    Prylad pk("Комп’ютер", 350, 8);
    chainyk.opys();
    cout << "  Споживання за місяць: " << chainyk.spozhyvannyaZaMisyac() << " кВт·год, вартість: "
         << chainyk.vartist(4.32) << " грн" << endl;
    pk.opys();
    cout << "  Споживання за місяць: " << pk.spozhyvannyaZaMisyac() << " кВт·год, вартість: "
         << pk.vartist(4.32) << " грн" << endl;
}
} // namespace t2_z4

// ----------------------------------------------------------------------------
// ТЕМА 2. ПРАКТИЧНЕ ЗАВДАННЯ 5
// Створіть приклад використання конструктора за замовчуванням і конструктора
// з параметрами для класу Payment.
// ----------------------------------------------------------------------------
namespace t2_z5 {

class Payment {
private:
    int    id;
    double suma;
    string sposib;
    string status;

public:
    // конструктор за замовчуванням
    Payment() : id(0), suma(0.0), sposib("не вказано"), status("створено") {
        cout << "  [виклик конструктора за замовчуванням]" << endl;
    }
    // конструктор з параметрами
    Payment(int i, double s, const string& m) : id(i), suma(s), sposib(m), status("створено") {
        cout << "  [виклик конструктора з параметрами]" << endl;
    }
    // деструктор
    ~Payment() { cout << "  [деструктор платежу №" << id << "]" << endl; }

    void pidtverdyty() { if (suma > 0 && status == "створено") status = "підтверджено"; }
    void povernuty()   { if (status == "підтверджено") status = "повернено"; }

    void print() const {
        cout << "Платіж №" << id << ": " << suma << " грн, " << sposib
             << ", статус: " << status << endl;
    }
};

void run() {
    zagolovok("ТЕМА 2, ЗАВДАННЯ 5 — клас Payment (конструктори)");
    Payment p1;                              // за замовчуванням
    Payment p2(1001, 1500.50, "картка");     // з параметрами
    p1.print();
    p2.print();
    p2.pidtverdyty();
    p2.print();
    p2.povernuty();
    p2.print();
}   // тут автоматично викликаються деструктори
} // namespace t2_z5

// ----------------------------------------------------------------------------
// ТЕМА 2. ПРАКТИЧНЕ ЗАВДАННЯ 6
// Розробіть ієрархію класів для предметної області «транспортний засіб».
// Поясніть, де використовується успадкування.
// ----------------------------------------------------------------------------
namespace t2_z6 {

class TransportnyiZasib {                    // базовий клас
protected:                                   // доступно нащадкам
    string marka;
    int    rik;
    double shvydkist;                        // макс. швидкість, км/год
public:
    TransportnyiZasib(const string& m, int r, double v) : marka(m), rik(r), shvydkist(v) {}
    void pokazaty() const {
        cout << marka << ", " << rik << " р., до " << shvydkist << " км/год";
    }
    double chasShliahu(double km) const { return km / shvydkist; }   // успадковується всіма
};

class Avtomobil : public TransportnyiZasib {         // успадкування: Автомобіль «є» транспортним засобом
    int dveri;
public:
    Avtomobil(const string& m, int r, double v, int d) : TransportnyiZasib(m, r, v), dveri(d) {}
    void pokazaty() const {
        cout << "Автомобіль: ";
        TransportnyiZasib::pokazaty();                // повторне використання коду базового класу
        cout << ", дверей: " << dveri << endl;
    }
};

class Vantazhivka : public TransportnyiZasib {
    double vantazhopidyomnist;                        // тонн
public:
    Vantazhivka(const string& m, int r, double v, double t)
        : TransportnyiZasib(m, r, v), vantazhopidyomnist(t) {}
    void pokazaty() const {
        cout << "Вантажівка: ";
        TransportnyiZasib::pokazaty();
        cout << ", вантажопідйомність: " << vantazhopidyomnist << " т" << endl;
    }
};

class Avtobus : public TransportnyiZasib {
    int mistsia;
public:
    Avtobus(const string& m, int r, double v, int s) : TransportnyiZasib(m, r, v), mistsia(s) {}
    void pokazaty() const {
        cout << "Автобус: ";
        TransportnyiZasib::pokazaty();
        cout << ", місць: " << mistsia << endl;
    }
};

void run() {
    zagolovok("ТЕМА 2, ЗАВДАННЯ 6 — ієрархія «транспортний засіб»");
    Avtomobil   a("Skoda Octavia", 2021, 210, 4);
    Vantazhivka v("MAN TGX", 2019, 90, 18);
    Avtobus     b("Neoplan", 2020, 100, 50);
    a.pokazaty();
    v.pokazaty();
    b.pokazaty();
    // chasShliahu() оголошено лише в базовому класі, але працює для всіх нащадків
    cout << "Час шляху 300 км: авто " << a.chasShliahu(300) << " год, вантажівка "
         << v.chasShliahu(300) << " год, автобус " << b.chasShliahu(300) << " год" << endl;
}
} // namespace t2_z6

// ----------------------------------------------------------------------------
// ТЕМА 2. ПРАКТИЧНЕ ЗАВДАННЯ 7
// Наведіть приклад ситуації, коли множинне успадкування може створити
// неоднозначність. Запропонуйте спосіб уникнення проблеми.
// ----------------------------------------------------------------------------
namespace t2_z7 {

// --- Ситуація 1: два базові класи мають метод з однаковою назвою -----------
class Printer {
public:
    void info() const { cout << "Принтер: друкує документи" << endl; }
};
class Scanner {
public:
    void info() const { cout << "Сканер: оцифровує документи" << endl; }
};
class MFP : public Printer, public Scanner {    // БФП (багатофункціональний пристрій)
public:
    // Спосіб уникнення №1: власна версія, що явно розв’язує неоднозначність
    void info() const {
        Printer::info();        // явне вказування області видимості
        Scanner::info();
    }
};

// --- Ситуація 2: «ромбоподібне» успадкування (проблема алмаза) -------------
class Device {
public:
    string serial;
    Device(const string& s = "SN-000") : serial(s) { cout << "  Device створено\n"; }
};
// Спосіб уникнення №2: віртуальне успадкування — Device буде в об’єкті один раз
class Printer2 : virtual public Device { public: Printer2() { cout << "  Printer2 створено\n"; } };
class Scanner2 : virtual public Device { public: Scanner2() { cout << "  Scanner2 створено\n"; } };
class MFP2 : public Printer2, public Scanner2 {
public:
    MFP2() : Device("SN-777") { cout << "  MFP2 створено\n"; }
};

void run() {
    zagolovok("ТЕМА 2, ЗАВДАННЯ 7 — неоднозначність при множинному успадкуванні");
    MFP m;
    // m.Printer::info();  - явний виклик конкретної версії
    // Якби в MFP не було власного info(), рядок  m.info();  не скомпілювався б:
    //   error: request for member 'info' is ambiguous
    m.info();
    m.Printer::info();

    cout << "Створення MFP2 з віртуальним успадкуванням:" << endl;
    MFP2 m2;
    cout << "Єдиний серійний номер: " << m2.serial << endl;   // без virtual було б неоднозначно
}
} // namespace t2_z7

// ----------------------------------------------------------------------------
// ТЕМА 2. ПРАКТИЧНЕ ЗАВДАННЯ 8
// Підготуйте фрагмент коду, який демонструє використання віртуальної функції
// та поліморфного виклику методу.
// ----------------------------------------------------------------------------
namespace t2_z8 {

class Pratsivnyk {
protected:
    string pib;
    double baza;
public:
    Pratsivnyk(const string& p, double b) : pib(p), baza(b) {}
    virtual ~Pratsivnyk() {}                         // віртуальний деструктор — обов’язково!
    virtual double zarplata() const { return baza; } // віртуальна функція
    virtual string posada() const { return "Працівник"; }
    void print() const {                              // один код — різна поведінка
        cout << posada() << " " << pib << ": " << zarplata() << " грн" << endl;
    }
};

class Menedzher : public Pratsivnyk {
    double premiya;
public:
    Menedzher(const string& p, double b, double pr) : Pratsivnyk(p, b), premiya(pr) {}
    double zarplata() const override { return baza + premiya; }
    string posada() const override { return "Менеджер"; }
};

class Prohramist : public Pratsivnyk {
    int godyn;                                        // понаднормові години
public:
    Prohramist(const string& p, double b, int g) : Pratsivnyk(p, b), godyn(g) {}
    double zarplata() const override { return baza + godyn * 300.0; }
    string posada() const override { return "Програміст"; }
};

void run() {
    zagolovok("ТЕМА 2, ЗАВДАННЯ 8 — віртуальні функції та поліморфізм");
    vector<unique_ptr<Pratsivnyk>> kolektyv;
    kolektyv.push_back(make_unique<Pratsivnyk>("Коваль І.", 15000));
    kolektyv.push_back(make_unique<Menedzher>("Мельник О.", 20000, 8000));
    kolektyv.push_back(make_unique<Prohramist>("Шевчук Д.", 35000, 10));

    double razom = 0;
    for (const auto& p : kolektyv) {
        p->print();                  // поліморфний виклик: вибір версії під час виконання
        razom += p->zarplata();
    }
    cout << "Фонд оплати праці: " << razom << " грн" << endl;
}
} // namespace t2_z8

// ----------------------------------------------------------------------------
// ТЕМА 2. ПРАКТИЧНЕ ЗАВДАННЯ 10
// Налаштуйте у VS Code мінімальний проект C++ з одним файлом .cpp,
// компіляцією у терміналі та запуском програми.
// (Кроки налаштування — у текстовому файлі; нижче — вміст такого мінімального
//  файлу hello.cpp)
// ----------------------------------------------------------------------------
namespace t2_z10 {
void run() {
    zagolovok("ТЕМА 2, ЗАВДАННЯ 10 — мінімальна програма для проєкту VS Code");
    cout << "Hello, C++ у VS Code!" << endl;
}
} // namespace t2_z10

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif
    t2_z1::run();
    t2_z2::run();
    t2_z4::run();
    t2_z5::run();
    t2_z6::run();
    t2_z7::run();
    t2_z8::run();
    t2_z10::run();
    return 0;
}
