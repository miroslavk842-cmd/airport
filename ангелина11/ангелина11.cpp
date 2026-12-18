#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <limits>
#include <algorithm>
#include <cctype>

using namespace std;

// ---------- Вспомогательные функции ввода ----------

string readString(const string& prompt) {
    cout << prompt;
    string s;
    getline(cin >> ws, s);
    return s;
}

int readInt(const string& prompt) {
    string line;
    int value;
    while (true) {
        cout << prompt;
        getline(cin, line);
        stringstream ss(line);
        if (ss >> value && ss.eof()) return value;
        cout << "Ошибка ввода. Введите целое число.\n";
    }
}

double readDouble(const string& prompt) {
    string line;
    double value;
    while (true) {
        cout << prompt;
        getline(cin, line);
        stringstream ss(line);
        if (ss >> value && ss.eof()) return value;
        cout << "Ошибка ввода. Введите число.\n";
    }
}

string toLower(string s) {
    transform(s.begin(), s.end(), s.begin(),
        [](unsigned char c) { return std::tolower(c); });
    return s;
}

// ---------- Класс "Пассажир" ----------

class Passenger {
public:
    string fullName;
    string passport;
    int age;

    Passenger() : age(0) {}

    Passenger(string name, string pass, int a)
        : fullName(std::move(name)), passport(std::move(pass)), age(a) {
    }

    void print() const {
        cout << "   Пассажир: " << fullName
            << " | Паспорт: " << passport
            << " | Возраст: " << age << endl;
    }
};

// ---------- Класс "Рейс" ----------

class Flight {
public:
    string number;
    string from;
    string to;
    string date;
    string time;
    int totalSeats;
    double price;
    vector<Passenger> passengers;

    Flight()
        : totalSeats(0), price(0.0) {
    }

    Flight(string num, string fromCity, string toCity,
        string depDate, string depTime,
        int seats, double ticketPrice)
        : number(std::move(num)),
        from(std::move(fromCity)),
        to(std::move(toCity)),
        date(std::move(depDate)),
        time(std::move(depTime)),
        totalSeats(seats),
        price(ticketPrice) {
    }

    int bookedSeats() const {
        return static_cast<int>(passengers.size());
    }

    int freeSeats() const {
        return totalSeats - bookedSeats();
    }

    bool hasPassenger(const string& passport) const {
        for (const auto& p : passengers) {
            if (p.passport == passport) return true;
        }
        return false;
    }

    bool addPassenger(const Passenger& p) {
        if (freeSeats() <= 0) return false;
        if (hasPassenger(p.passport)) return false;
        passengers.push_back(p);
        return true;
    }

    bool removePassenger(const string& passport) {
        for (auto it = passengers.begin(); it != passengers.end(); ++it) {
            if (it->passport == passport) {
                passengers.erase(it);
                return true;
            }
        }
        return false;
    }

    void printShort() const {
        cout << left << setw(10) << number
            << setw(18) << (from + " - " + to)
            << setw(12) << date
            << setw(8) << time
            << setw(10) << (to_string(bookedSeats()) + "/" + to_string(totalSeats))
            << fixed << setprecision(2) << price << " руб." << endl;
    }

    void printFull() const {
        cout << "\n=== Рейс " << number << " ===\n";
        cout << "Направление: " << from << " -> " << to << endl;
        cout << "Дата: " << date << " | Время: " << time << endl;
        cout << "Места: " << bookedSeats() << "/" << totalSeats
            << " | Свободно: " << freeSeats() << endl;
        cout << fixed << setprecision(2) << "Цена билета: " << price << " руб.\n";

        if (passengers.empty()) {
            cout << "Пассажиров нет.\n";
        }
        else {
            cout << "Пассажиры:\n";
            for (const auto& p : passengers) {
                p.print();
            }
        }
        cout << "==============================\n";
    }
};

// ---------- Класс "Авиакомпания" ----------

class Airline {
private:
    vector<Flight> flights;

public:
    bool isEmpty() const {
        return flights.empty();
    }

    Flight* findFlight(const string& number) {
        for (auto& f : flights) {
            if (f.number == number) return &f;
        }
        return nullptr;
    }

    bool addFlight(const Flight& f) {
        if (findFlight(f.number) != nullptr) {
            cout << "Рейс с номером " << f.number << " уже существует.\n";
            return false;
        }
        flights.push_back(f);
        cout << "Рейс " << f.number << " успешно добавлен.\n";
        return true;
    }

    bool removeFlight(const string& number) {
        for (auto it = flights.begin(); it != flights.end(); ++it) {
            if (it->number == number) {
                flights.erase(it);
                cout << "Рейс " << number << " удалён.\n";
                return true;
            }
        }
        cout << "Рейс " << number << " не найден.\n";
        return false;
    }

    bool bookTicket(const string& flightNumber, const Passenger& p) {
        Flight* f = findFlight(flightNumber);
        if (!f) {
            cout << "Рейс " << flightNumber << " не найден.\n";
            return false;
        }
        if (f->freeSeats() <= 0) {
            cout << "На рейсе " << flightNumber << " нет свободных мест.\n";
            return false;
        }
        if (f->hasPassenger(p.passport)) {
            cout << "Пассажир с паспортом " << p.passport
                << " уже забронирован на этот рейс.\n";
            return false;
        }
        if (f->addPassenger(p)) {
            cout << "Билет успешно забронирован: "
                << p.fullName << " на рейс " << flightNumber << ".\n";
            return true;
        }
        return false;
    }

    bool cancelBooking(const string& flightNumber, const string& passport) {
        Flight* f = findFlight(flightNumber);
        if (!f) {
            cout << "Рейс " << flightNumber << " не найден.\n";
            return false;
        }
        if (f->removePassenger(passport)) {
            cout << "Бронирование отменено.\n";
            return true;
        }
        cout << "Пассажир с паспортом " << passport
            << " не найден на рейсе " << flightNumber << ".\n";
        return false;
    }

    void showAllFlights() const {
        if (flights.empty()) {
            cout << "Рейсов нет.\n";
            return;
        }

        cout << "\nСписок рейсов:\n";
        cout << left << setw(10) << "Номер"
            << setw(18) << "Направление"
            << setw(12) << "Дата"
            << setw(8) << "Время"
            << setw(10) << "Места"
            << "Цена\n";
        cout << string(75, '-') << endl;

        for (const auto& f : flights) {
            f.printShort();
        }
        cout << endl;
    }

    void showFlightDetails(const string& number) {
        Flight* f = findFlight(number);
        if (!f) {
            cout << "Рейс " << number << " не найден.\n";
            return;
        }
        f->printFull();
    }

    void searchByDestination(const string& destination) const {
        string query = toLower(destination);
        bool found = false;

        cout << "\nРезультаты поиска по направлению \"" << destination << "\":\n";
        for (const auto& f : flights) {
            if (toLower(f.to).find(query) != string::npos ||
                toLower(f.from).find(query) != string::npos) {
                f.printShort();
                found = true;
            }
        }

        if (!found) {
            cout << "Рейсы не найдены.\n";
        }
    }

    void showReport() const {
        int totalFlights = static_cast<int>(flights.size());
        int totalSeats = 0;
        int booked = 0;

        for (const auto& f : flights) {
            totalSeats += f.totalSeats;
            booked += f.bookedSeats();
        }
        double load = totalSeats > 0
            ? (static_cast<double>(booked) / totalSeats) * 100.0
            : 0.0;

        cout << "\n===== ОТЧЁТ ПО АВИАКОМПАНИИ =====\n";
        cout << "Всего рейсов: " << totalFlights << endl;
        cout << "Всего мест: " << totalSeats << endl;
        cout << "Забронировано мест: " << booked << endl;
        cout << "Свободно мест: " << (totalSeats - booked) << endl;
        cout << fixed << setprecision(2)
            << "Загруженность: " << load << "%\n";
        cout << "==================================\n";
    }

    void saveToFile(const string& filename) const {
        ofstream out(filename);
        if (!out) {
            cout << "Не удалось открыть файл для записи: " << filename << endl;
            return;
        }

        for (const auto& f : flights) {
            out << "FLIGHT|" << f.number << "|" << f.from << "|" << f.to
                << "|" << f.date << "|" << f.time << "|" << f.totalSeats
                << "|" << f.price << "\n";

            for (const auto& p : f.passengers) {
                out << "PASS|" << f.number << "|" << p.fullName
                    << "|" << p.passport << "|" << p.age << "\n";
            }
        }

        out.close();
        cout << "Данные сохранены в файл " << filename << endl;
    }

    bool loadFromFile(const string& filename) {
        ifstream in(filename);
        if (!in) {
            return false;
        }

        flights.clear();
        string line;

        while (getline(in, line)) {
            if (line.empty()) continue;

            stringstream ss(line);
            string type;
            getline(ss, type, '|');

            if (type == "FLIGHT") {
                string num, fromCity, toCity, date, time, seatsStr, priceStr;

                getline(ss, num, '|');
                getline(ss, fromCity, '|');
                getline(ss, toCity, '|');
                getline(ss, date, '|');
                getline(ss, time, '|');
                getline(ss, seatsStr, '|');
                getline(ss, priceStr, '|');

                int seats = stoi(seatsStr);
                double price = stod(priceStr);

                flights.emplace_back(num, fromCity, toCity, date, time,
                    seats, price);
            }
            else if (type == "PASS") {
                string flightNumber, name, passport, ageStr;

                getline(ss, flightNumber, '|');
                getline(ss, name, '|');
                getline(ss, passport, '|');
                getline(ss, ageStr, '|');

                int age = stoi(ageStr);

                Flight* f = findFlight(flightNumber);
                if (f != nullptr) {
                    f->addPassenger(Passenger(name, passport, age));
                }
            }
        }

        in.close();
        cout << "Данные загружены из файла " << filename << endl;
        return true;
    }
};

// ---------- Начальные данные для демонстрации ----------

void seedData(Airline& airline) {
    airline.addFlight(Flight("SU101", "Москва", "Санкт-Петербург",
        "2026-05-12", "10:00", 100, 4500.00));
    airline.addFlight(Flight("SU202", "Москва", "Сочи",
        "2026-05-14", "14:30", 150, 7800.00));
    airline.addFlight(Flight("SU303", "Минск", "Москва",
        "2026-05-15", "08:15", 120, 5200.00));

    airline.bookTicket("SU101", Passenger("Иванов Иван Иванович",
        "AB123456", 30));
    airline.bookTicket("SU202", Passenger("Петрова Анна Сергеевна",
        "CD654321", 27));
}

// ---------- Главное меню ----------

int main() {
    setlocale(LC_ALL, "Russian");

    Airline airline;
    const string filename = "airline_data.txt";

    if (!airline.loadFromFile(filename)) {
        cout << "Файл данных не найден. Загружены демонстрационные данные.\n";
        seedData(airline);
    }

    if (airline.isEmpty()) {
        seedData(airline);
    }

    int choice;

    do {
        cout << "\n===== СИСТЕМА АВИАКОМПАНИИ =====\n";
        cout << "1. Добавить рейс\n";
        cout << "2. Показать все рейсы\n";
        cout << "3. Показать информацию о рейсе\n";
        cout << "4. Поиск рейса по направлению\n";
        cout << "5. Забронировать билет\n";
        cout << "6. Отменить бронирование\n";
        cout << "7. Удалить рейс\n";
        cout << "8. Отчёт по загруженности\n";
        cout << "9. Сохранить данные в файл\n";
        cout << "10. Загрузить данные из файла\n";
        cout << "0. Выход\n";
        cout << "Выберите действие: ";

        choice = readInt("");

        switch (choice) {
        case 1: {
            string number = readString("Номер рейса: ");
            string from = readString("Город отправления: ");
            string to = readString("Город прибытия: ");
            string date = readString("Дата вылета (ГГГГ-ММ-ДД): ");
            string time = readString("Время вылета (ЧЧ:ММ): ");
            int seats = readInt("Количество мест: ");
            double price = readDouble("Цена билета: ");

            airline.addFlight(Flight(number, from, to, date, time,
                seats, price));
            break;
        }

        case 2:
            airline.showAllFlights();
            break;

        case 3: {
            string number = readString("Введите номер рейса: ");
            airline.showFlightDetails(number);
            break;
        }

        case 4: {
            string destination = readString("Введите направление/город: ");
            airline.searchByDestination(destination);
            break;
        }

        case 5: {
            string flightNumber = readString("Номер рейса: ");
            string name = readString("ФИО пассажира: ");
            string passport = readString("Номер паспорта: ");
            int age = readInt("Возраст: ");

            airline.bookTicket(flightNumber,
                Passenger(name, passport, age));
            break;
        }

        case 6: {
            string flightNumber = readString("Номер рейса: ");
            string passport = readString("Номер паспорта пассажира: ");
            airline.cancelBooking(flightNumber, passport);
            break;
        }

        case 7: {
            string number = readString("Номер рейса для удаления: ");
            airline.removeFlight(number);
            break;
        }

        case 8:
            airline.showReport();
            break;

        case 9:
            airline.saveToFile(filename);
            break;

        case 10:
            airline.loadFromFile(filename);
            break;

        case 0:
            cout << "Выход из программы.\n";
            break;

        default:
            cout << "Неверный выбор. Попробуйте снова.\n";
        }

    } while (choice != 0);

    return 0;
}