#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <random>
#include <locale>

using namespace std;

// генерация случайного прироста 1..5
int randomDelta(mt19937& gen) {
    uniform_int_distribution<int> dist(1, 5);
    return dist(gen);
}

class Musician {
private:
    string firstName;
    string lastName;
    string gender;      // "М" / "Ж"
    int birthYear;
    string instrument;  // "клавиши", "гитара", и т.п.
    int rating;         // суммарный рейтинг

public:
    Musician() {
        firstName = "";
        lastName = "";
        gender = "";
        birthYear = 2000;
        instrument = "";
        rating = 0;
    }

    Musician(const string& fn, const string& ln,
        const string& g, int by,
        const string& inst, int r) {
        firstName = fn;
        lastName = ln;
        gender = g;
        birthYear = by;
        instrument = inst;
        rating = r;
    }

    // сеттеры
    void setFirstName(const string& fn) { firstName = fn; }
    void setLastName(const string& ln) { lastName = ln; }
    void setGender(const string& g) { gender = g; }
    void setBirthYear(int y) { birthYear = y; }
    void setInstrument(const string& i) { instrument = i; }

    // добавление к рейтингу
    void addToRating(int delta) { rating += delta; }

    int  getRating() const { return rating; }
    string getInstrument() const { return instrument; }

    // клавишник?
    bool isKeyboard() const {
        // можно подстроить под свои названия
        return instrument == "клавиши" ||
            instrument == "клавишные" ||
            instrument == "пианино" ||
            instrument == "синтезатор";
    }

    void print() const {
        cout << lastName << " " << firstName
            << " (" << instrument << "), рейтинг = "
            << rating << endl;
    }
};

// сортировка: сначала клавишники, потом остальные;
// внутри каждой группы — по рейтингу по убыванию
void sortMusicians(Musician* arr[], int n) {
    sort(arr, arr + n, [](Musician* a, Musician* b) {
        bool ak = a->isKeyboard();
        bool bk = b->isKeyboard();
        if (ak != bk)          // один клавишник, другой нет
            return ak > bk;    // клавишник идёт раньше
        return a->getRating() > b->getRating(); // по рейтингу
        });
}

int main() {
    setlocale(LC_ALL, "Russian");

    // 3 музыканта в стеке
    Musician m1, m2, m3;

    m1.setFirstName("Илья");
    m1.setLastName("Северов");
    m1.setGender("М");
    m1.setBirthYear(2005);
    m1.setInstrument("клавиши");        // клавишник

    m2.setFirstName("Мишель");
    m2.setLastName("Назаренко");
    m2.setGender("Ж");
    m2.setBirthYear(2006);
    m2.setInstrument("гитара");

    m3.setFirstName("Артем");
    m3.setLastName("Петров");
    m3.setGender("М");
    m3.setBirthYear(2005);
    m3.setInstrument("ударные");

    // 1 музыкант в куче
    Musician* m4 = new Musician(
        "Юлия", "Авросева", "Ж", 2006,
        "клавишные",        // тоже клавишник
        0                   // начальный рейтинг
    );

    // генерация случайных голосов
    random_device rd;
    mt19937 gen(rd());

    // имитация 3 концертов
    for (int concert = 1; concert <= 3; ++concert) {
        cout << "Концерт " << concert << endl;
        m1.addToRating(randomDelta(gen));
        m2.addToRating(randomDelta(gen));
        m3.addToRating(randomDelta(gen));
        m4->addToRating(randomDelta(gen));
    }

    // массив указателей для сортировки
    Musician* arr[4] = { &m1, &m2, &m3, m4 };

    sortMusicians(arr, 4);

    cout << "\nМузыканты по убыванию рейтинга "
        "(клавишники впереди):\n";
    for (int i = 0; i < 4; ++i)
        arr[i]->print();

    delete m4;
    return 0;
}
