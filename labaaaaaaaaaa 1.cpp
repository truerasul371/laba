
#include <iostream>
#include <vector>
#include <string>
#include <limits>

using namespace std;

class station {
public:
    string name;          // Название станции
    int sold_tickets;     // Количество проданных билетов
    int total_seats;      // Общее количество мест
    float ticket_price;   // Цена билета

    // Метод для расчета выручки от непроданных билетов
    void calculate_unsold_revenue() {
        int unsold_tickets = total_seats - sold_tickets;  // Вычисляем количество непроданных билетов
        cout << "Revenue from unsold tickets: " << fixed << ticket_price * unsold_tickets << endl;  // Выводим выручку
    }
};

// Основная функция меню для взаимодействия с пользователем
void menu(vector<station>* stations) {
    int choice = 0;
    // Вывод меню с доступными опциями
    cout << "Menu:" << endl;
    cout << "1. Add station" << endl;
    cout << "2. Show stations" << endl;
    cout << "3. Calculate revenue from unsold tickets" << endl;
    cout << "4. Exit" << endl;
    cin >> choice;  // Получаем выбор пользователя
    cin.clear();    // Очищаем флаги ошибок
    cin.ignore(numeric_limits<streamsize>::max(), '\n');  // Очищаем буфер ввода

    // Проверка корректности выбора
    if (!(1 <= choice && choice <= 4)) {
        cout << "Incorrect choice!" << endl;
        return;
    }

    // Опция 1: Добавление новой станции
    if (choice == 1) {
        string station_name;
        station new_station;
        int sold_tickets_input;
        int total_seats_input;
        float ticket_price_input;

        // Получение названия станции
        cout << "Station name:" << endl;
        cin >> station_name;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        // Проверка на существование станции с таким же названием
        for (auto it = stations->begin(); it != stations->end(); ++it) {
            if (it->name == station_name) {
                cout << "This station already exists!" << endl;
                return;
            }
        }

        new_station.name = station_name;  // Установка названия станции

        // Получение количества проданных билетов
        cout << "Number of sold tickets: " << endl;
        cin >> sold_tickets_input;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        // Валидация количества проданных билетов
        if (sold_tickets_input < 0 || sold_tickets_input > 2000000000) {
            cout << "Incorrect value!" << endl;
            return;
        }

        // Получение общего количества мест
        cout << "Total number of seats: " << endl;
        cin >> total_seats_input;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        // Валидация общего количества мест
        if (total_seats_input < 1 || total_seats_input > 2000000000) {
            cout << "Incorrect value!" << endl;
            return;
        }

        // Проверка логической корректности: проданные билеты не могут превышать общее количество мест
        if (sold_tickets_input > total_seats_input) {
            cout << "Incorrect! Sold tickets > total seats" << endl;
            return;
        }

        // Получение цены билета
        cout << "Ticket price: " << endl;
        cin >> ticket_price_input;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        // Валидация цены билета
        if (ticket_price_input < 0 || ticket_price_input > 2000000000) {
            cout << "Incorrect value!" << endl;
            return;
        }

        // Установка значений для новой станции и добавление в вектор
        new_station.sold_tickets = sold_tickets_input;
        new_station.total_seats = total_seats_input;
        new_station.ticket_price = ticket_price_input;
        stations->push_back(new_station);
        cout << "Station added!" << endl;
    }

    // Опция 2: Показать все станции
    if (choice == 2) {
        // Проверка наличия станций
        if (stations->size() == 0) {
            cout << "No stations!" << endl;
            return;
        }
        cout << "Stations:" << endl;
        // Вывод названий всех станций
        for (auto it = stations->begin(); it != stations->end(); ++it) {
            cout << it->name << endl;
        }
    }

    // Опция 3: Расчет выручки от непроданных билетов для конкретной станции
    if (choice == 3) {
        // Проверка наличия станций
        if (stations->size() == 0) {
            cout << "No stations!" << endl;
            return;
        }
        string station_to_calculate;
        // Вывод списка станций для выбора
        cout << "Stations:" << endl;
        for (auto it = stations->begin(); it != stations->end(); ++it) {
            cout << it->name << endl;
        }
        // Получение названия станции для расчета
        cout << "Station to calculate:" << endl;
        cin >> station_to_calculate;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        // Поиск станции и расчет выручки
        for (auto it = stations->begin(); it != stations->end(); ++it) {
            if (it->name == station_to_calculate) {
                it->calculate_unsold_revenue();  // Вызов метода расчета
                return;
            }
        }
        cout << "No stations with this name!" << endl;  // Станция не найдена
    }

    // Опция 4: Выход из программы
    if (choice == 4) {
        exit(0);  // Завершение программы
    }
}

// Главная функция программы
int main() {
    vector<station> stations;  // Вектор для хранения данных о станциях
    while (true) {
        menu(&stations);  // Бесконечный вызов меню
    }
    return 0;
}
