#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <limits>
#include <stdexcept>
#include <cctype>
#include <sstream> 

// Перечисление 
enum class TicketType {
    Economy = 0,
    Business = 1,
    FirstClass = 2
};

//Классы 

// Класс Passenger: представляет пассажира
class Passenger {
private:
    std::string passportNumber;
    std::string fullName;

public:
    // Конструктор
    Passenger(const std::string& passport, const std::string& name)
        : passportNumber(passport), fullName(name) {
        // Проверки внутри конструктора
        if (passport.length() < 6 || passport.length() > 20) {
            throw std::invalid_argument("Неверный формат паспортных данных. Длина должна быть от 6 до 20 символов и содержать только буквы.");
        }
        if (name.empty() || !std::all_of(name.begin(), name.end(), [](char c) {
            return std::isalpha(static_cast<unsigned char>(c)) || std::isspace(static_cast<unsigned char>(c));
            })) {
            throw std::invalid_argument("Неверный формат ФИО. Разрешены только буквы и пробелы.");
        }
    }

    // Деструктор 
    ~Passenger() {

    }

    // Геттеры
    const std::string& getPassportNumber() const { return passportNumber; }
    const std::string& getFullName() const { return fullName; }

    // Сеттеры 
    void setPassportNumber(const std::string& passport) {
        if (passport.length() >= 6 && passport.length() <= 20) {
            this->passportNumber = passport;
        }
        else {
            throw std::invalid_argument("Неверный формат паспортных данных. Длина должна быть от 6 до 20 символов.");
        }
    }

    void setFullName(const std::string& name) {
        if (!name.empty() && std::all_of(name.begin(), name.end(), [](char c) {
            return std::isalpha(static_cast<unsigned char>(c)) || std::isspace(static_cast<unsigned char>(c));
            })) {
            this->fullName = name;
        }
        else {
            throw std::invalid_argument("Неверный формат ФИО. Разрешены только буквы и пробелы.");
        }
    }

    // Оператор вывода
    friend std::ostream& operator<<(std::ostream& os, const Passenger& p) {
        os << "Пассажир: " << p.fullName << ", Паспорт: " << p.passportNumber;
        return os;
    }
};

// Класс Fare: представляет тариф на направление
class Fare {
private:
    std::string direction;
    double basePrice;
    double multiplier; // Для льгот, скидок и т.д.

public:
    // Конструктор
    Fare(const std::string& dir, double price, double mult = 1.0)
        : direction(dir), basePrice(price), multiplier(mult) {
        if (dir.empty()) {
            throw std::invalid_argument("Название направления не может быть пустым.");
        }
        if (price < 0) {
            throw std::invalid_argument("Цена не может быть отрицательной.");
        }
        if (mult <= 0) {
            throw std::invalid_argument("Множитель не может быть отрицательным или нулевым.");
        }
    }

    // Деструктор 
    ~Fare() {

    }

    // Геттеры
    const std::string& getDirection() const { return direction; }
    double getBasePrice() const { return basePrice; }
    double getMultiplier(TicketType type) const {
        switch (type) {
        case TicketType::Business: return 1.5 * multiplier;
        case TicketType::FirstClass: return 2.0 * multiplier;
        default: return multiplier; // Economy
        }
    }

    // Сеттеры 
    void setDirection(const std::string& dir) {
        if (!dir.empty()) {
            this->direction = dir;
        }
        else {
            throw std::invalid_argument("Название направления не может быть пустым.");
        }
    }

    void setBasePrice(double price) {
        if (price >= 0) {
            this->basePrice = price;
        }
        else {
            throw std::invalid_argument("Цена не может быть отрицательной.");
        }
    }

    void setMultiplier(double mult) {
        if (mult > 0) {
            this->multiplier = mult;
        }
        else {
            throw std::invalid_argument("Множитель не может быть отрицательным или нулевым.");
        }
    }

    // Оператор вывода
    friend std::ostream& operator<<(std::ostream& os, const Fare& f) {
        os << "Направление: " << f.direction << ", Базовая цена: " << f.basePrice << ", Множитель: " << f.multiplier;
        return os;
    }
};

// Класс Ticket: представляет купленный билет
class Ticket {
private:
    Passenger* passenger; // Указатель, так как Passenger управляется вне Ticket
    Fare* fare;          // Указатель, так как Fare управляется вне Ticket
    TicketType ticketType;

public:
    // Конструктор
    Ticket(Passenger* p, Fare* f, TicketType type)
        : passenger(p), fare(f), ticketType(type) {
        if (!p || !f) {
            throw std::invalid_argument("Пассажир и тариф не могут быть нулевыми.");
        }
    }

    // Деструктор
    ~Ticket() {

    }

    // Геттеры
    Passenger* getPassenger() const { return passenger; }
    Fare* getFare() const { return fare; }
    TicketType getTicketType() const { return ticketType; }

    // Расчет стоимости билета
    double calculatePrice() const {
        if (fare) {
            return fare->getBasePrice() * fare->getMultiplier(ticketType);
        }
        return 0.0;
    }

    // Оператор вывода
    friend std::ostream& operator<<(std::ostream& os, const Ticket& t) {
        os << "Билет для " << *t.passenger << " на направление " << t.fare->getDirection()
            << " (Тип: " << static_cast<int>(t.ticketType) << "), Цена: " << t.calculatePrice();
        return os;
    }
};

// Singleton: Класс TicketOffice 
class TicketOffice {
private:
    std::vector<Fare> fares;
    std::vector<Passenger> passengers;
    std::vector<Ticket> tickets;

    // Приватный конструктор (Singleton)
    TicketOffice() = default;

    // Запрещаем копирование и присваивание (Singleton)
    TicketOffice(const TicketOffice&) = delete;
    TicketOffice& operator=(const TicketOffice&) = delete;

    // Статический указатель на единственный экземпляр (Singleton)
    static TicketOffice* instance_ptr;

public:
    // Деструктор (Singleton) 
    ~TicketOffice() {

    }

    // Singleton: метод получения экземпляра 
    static TicketOffice* getInstance() {
        if (instance_ptr == nullptr) {
            instance_ptr = new TicketOffice();
        }
        return instance_ptr;
    }

    // Singleton: метод уничтожения экземпляра
    static void destroyInstance() {
        if (instance_ptr != nullptr) {
            delete instance_ptr;
            instance_ptr = nullptr;
        }
    }

    //  Основные функции системы 

    // 1. Ввод тарифа
    void addFare(const Fare& fare) {
        // Проверка на уникальность направления
        auto it = std::find_if(fares.begin(), fares.end(),
            [&fare](const Fare& f) { return f.getDirection() == fare.getDirection(); });
        if (it != fares.end()) {
            throw std::invalid_argument("Тариф для этого направления уже существует.");
        }
        fares.push_back(fare);
    }

    // 2. Регистрация пассажира
    void registerPassenger(const std::string& passport, const std::string& name) {
        // Проверка на уникальность паспорта
        auto it = std::find_if(passengers.begin(), passengers.end(),
            [&passport](const Passenger& p) { return p.getPassportNumber() == passport; });
        if (it != passengers.end()) {
            throw std::invalid_argument("Пассажир с таким паспортом уже зарегистрирован.");
        }
        passengers.emplace_back(passport, name); // Используем emplace_back для конструирования на месте
    }

    // Вспомогательная функция: поиск пассажира по паспорту
    Passenger* findPassenger(const std::string& passport) {
        auto it = std::find_if(passengers.begin(), passengers.end(),
            [&passport](const Passenger& p) { return p.getPassportNumber() == passport; });
        if (it != passengers.end()) {
            return &(*it);
        }
        return nullptr;
    }

    // Вспомогательная функция: поиск тарифа по направлению
    Fare* findFare(const std::string& direction) {
        auto it = std::find_if(fares.begin(), fares.end(),
            [&direction](const Fare& f) { return f.getDirection() == direction; });
        if (it != fares.end()) {
            return &(*it);
        }
        return nullptr;
    }

    // 3. Регистрация покупки билета
    void purchaseTicket(const std::string& passport, const std::string& direction, TicketType type) {
        Passenger* passenger = findPassenger(passport);
        if (!passenger) {
            throw std::invalid_argument("Пассажир с указанным паспортом не найден.");
        }

        Fare* fare = findFare(direction);
        if (!fare) {
            throw std::invalid_argument("Тариф для указанного направления не найден.");
        }

        tickets.emplace_back(passenger, fare, type); // Используем emplace_back
    }

    // 4. Подсчет общей стоимости реализованных билетов для конкретного пассажира
    double calculateTotalCostForPassenger(const std::string& passport) {
        double total = 0.0;
        for (const auto& ticket : tickets) {
            if (ticket.getPassenger()->getPassportNumber() == passport) {
                total += ticket.calculatePrice();
            }
        }
        return total;
    }

    // 5. Поиск клиента, заплатившего наибольшую стоимость за билеты
    Passenger* findTopSpender() {
        if (tickets.empty()) return nullptr; // Нет билетов - нет топ-плательщика

        Passenger* topPassenger = nullptr;
        double maxCost = -1.0;

        for (const auto& passenger : passengers) { // Проходим по всем зарегистрированным пассажирам
            double cost = calculateTotalCostForPassenger(passenger.getPassportNumber());
            if (cost > maxCost) {
                maxCost = cost;
                topPassenger = const_cast<Passenger*>(&passenger); // const_cast для возврата неконстантного указателя
            }
        }

        return topPassenger;
    }

    // 6. Вывести список пассажиров, купивших билет на указанное направление
    std::vector<Passenger*> getPassengersByDirection(const std::string& direction) {
        std::vector<Passenger*> result;
        for (const auto& ticket : tickets) {
            if (ticket.getFare()->getDirection() == direction) {
                result.push_back(ticket.getPassenger());
            }
        }
        // Удаляем дубликаты
        std::sort(result.begin(), result.end());
        result.erase(std::unique(result.begin(), result.end()), result.end());
        return result;
    }

    // Вспомогательные функции для вывода 
    void printAllFares() const {
        if (fares.empty()) {
            std::cout << "Нет доступных тарифов." << std::endl;
            return;
        }
        for (const auto& fare : fares) {
            std::cout << fare << std::endl;
        }
    }

    void printAllPassengers() const {
        if (passengers.empty()) {
            std::cout << "Нет зарегистрированных пассажиров." << std::endl;
            return;
        }
        for (const auto& passenger : passengers) {
            std::cout << passenger << std::endl;
        }
    }

    void printAllTickets() const {
        if (tickets.empty()) {
            std::cout << "Нет проданных билетов." << std::endl;
            return;
        }
        for (const auto& ticket : tickets) {
            std::cout << ticket << std::endl;
        }
    }
};

// Инициализация статического члена класса (Singleton)
TicketOffice* TicketOffice::instance_ptr = nullptr;

// Ввод/вывод и проверки вне классов 

// Функция для очистки буфера ввода
void clearInputBuffer() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

// Функция для проверки целого числа
bool isValidInteger(const std::string& str, int& result) {
    if (str.empty() || str.find_first_not_of(" \t\r\n") == std::string::npos) {
        return false;
    }
    std::istringstream iss(str);
    iss >> result;
    std::string remainder;
    iss >> remainder;
    return iss.eof() && remainder.empty();
}

// Функция для проверки числа с плавающей точкой
bool isValidDouble(const std::string& str, double& result) {
    if (str.empty() || str.find_first_not_of(" \t\r\n") == std::string::npos) {
        return false;
    }
    for (char c : str) {
        if (!std::isdigit(static_cast<unsigned char>(c)) && c != '.' && c != ',' &&
            c != '-' && c != '+' && c != 'e' && c != 'E' && !std::isspace(static_cast<unsigned char>(c))) {
            return false;
        }
    }
    std::istringstream iss(str);
    iss >> result;
    std::string remainder;
    iss >> remainder;
    return iss.eof() && remainder.empty();
}

// Функция для ввода строки без пробелов (например, паспорт)
std::string inputStringNoSpaces(const std::string& prompt) {
    while (true) {
        std::cout << prompt;
        std::string input;
        std::cin >> input; // cin >> автоматически останавливается на пробеле
        if (std::cin.fail()) {
            std::cout << "Ошибка чтения. Повторите ввод.\n";
            clearInputBuffer();
            continue;
        }
        if (!input.empty()) {
            return input;
        }
        else {
            std::cout << "Пустая строка недопустима. Повторите ввод.\n";
        }
    }
}

// Функция для ввода строки с пробелами (например, ФИО)
std::string inputStringWithSpaces(const std::string& prompt) {
    while (true) {
        std::cout << prompt;
        std::string input;
        std::cin.ignore();
        std::getline(std::cin, input);
        if (std::cin.fail()) {
            std::cout << "Ошибка чтения. Повторите ввод.\n";
            clearInputBuffer();
            continue;
        }
        // Убираем пробелы в начале и в конце
        size_t start = input.find_first_not_of(" \t\r\n");
        size_t end = input.find_last_not_of(" \t\r\n");
        if (start != std::string::npos) {
            input = input.substr(start, end - start + 1);
        }
        else {
            input.clear(); // строка состояла только из пробелов
        }
        if (!input.empty()) {
            return input;
        }
        else {
            std::cout << "Пустая строка недопустима. Повторите ввод.\n";
        }
    }
}

// Функция для ввода числа с плавающей точкой с проверкой
double inputDouble(const std::string& prompt, double minValue = 0.0, double maxValue = 1000000.0) {
    while (true) {
        std::string input = inputStringNoSpaces(prompt);
        double value;
        if (isValidDouble(input, value)) {
            if (value >= minValue && value <= maxValue) {
                return value;
            }
            else {
                std::cout << "Значение должно быть в диапазоне [" << minValue << ", " << maxValue << "].\n";
            }
        }
        else {
            std::cout << "Некорректный ввод. Введите число.\n";
        }
    }
}

// Функция для ввода целого числа с проверкой
int inputInt(const std::string& prompt, int minValue = std::numeric_limits<int>::min(), int maxValue = std::numeric_limits<int>::max()) {
    while (true) {
        std::string input = inputStringNoSpaces(prompt);
        int value;
        if (isValidInteger(input, value)) {
            if (value >= minValue && value <= maxValue) {
                return value;
            }
            else {
                std::cout << "Значение должно быть в диапазоне [" << minValue << ", " << maxValue << "].\n";
            }
        }
        else {
            std::cout << "Некорректный ввод. Введите целое число.\n";
        }
    }
}

// Функция для получения TicketType от пользователя с проверкой
TicketType getTicketTypeFromUser() {
    int choice = inputInt("Выберите тип билета (0 - Economy, 1 - Business, 2 - First Class): ", 0, 2);
    return static_cast<TicketType>(choice);
}

int main() {
    setlocale(LC_ALL, "Russian");
    srand(time(0));

    // Получаем единственный экземпляр кассы вокзала (Singleton)
    TicketOffice* office = TicketOffice::getInstance();

    int choice;

    do {
        std::cout << "\nМеню вокзальной кассы " << std::endl;
        std::cout << "1. Ввести тариф" << std::endl;
        std::cout << "2. Зарегистрировать пассажира" << std::endl;
        std::cout << "3. Купить билет" << std::endl;
        std::cout << "4. Рассчитать стоимость билетов для пассажира" << std::endl;
        std::cout << "5. Вывести пассажиров по направлению" << std::endl;
        std::cout << "6. Найти клиента, заплатившего больше всего" << std::endl;
        std::cout << "7. Показать все тарифы" << std::endl;
        std::cout << "8. Показать всех пассажиров" << std::endl;
        std::cout << "9. Показать все проданные билеты" << std::endl;
        std::cout << "0. Выход" << std::endl;
        std::cout << "Выберите действие: ";
        choice = inputInt("", 0, 9); // Проверка ввода меню

        try {
            switch (choice) {
            case 1: {
                std::string dir = inputStringNoSpaces("Введите направление: ");
                double price = inputDouble("Введите базовую цену: ", 0.01); // Цена не может быть 0 или отрицательной
                double mult = inputDouble("Введите множитель (например, 1.2 для льгот): ", 0.01); // Множитель не может быть 0 или отрицательным
                Fare fare(dir, price, mult);
                office->addFare(fare);
                std::cout << "Тариф добавлен." << std::endl;
                break;
            }
            case 2: {
                std::string passport = inputStringNoSpaces("Введите номер паспорта: ");
                std::string name = inputStringWithSpaces("Введите ФИО: ");
                office->registerPassenger(passport, name);
                std::cout << "Пассажир зарегистрирован." << std::endl;
                break;
            }
            case 3: {
                std::string passport = inputStringNoSpaces("Введите номер паспорта пассажира: ");
                std::string direction = inputStringNoSpaces("Введите направление: ");
                TicketType type = getTicketTypeFromUser();
                office->purchaseTicket(passport, direction, type);
                std::cout << "Билет куплен." << std::endl;
                break;
            }
            case 4: {
                std::string passport = inputStringNoSpaces("Введите номер паспорта пассажира: ");
                double total = office->calculateTotalCostForPassenger(passport);
                std::cout.setf(std::ios::fixed);
                std::cout.precision(2);
                std::cout << "Общая стоимость билетов для пассажира: " << total << std::endl;
                break;
            }
            case 5: {
                std::string direction = inputStringNoSpaces("Введите направление: ");
                auto passengers = office->getPassengersByDirection(direction);
                if (passengers.empty()) {
                    std::cout << "На это направление никто не покупал билеты." << std::endl;
                }
                else {
                    std::cout << "Пассажиры, купившие билеты на направление " << direction << ":" << std::endl;
                    for (auto p : passengers) {
                        std::cout << *p << std::endl;
                    }
                }
                break;
            }
            case 6: {
                Passenger* top = office->findTopSpender();
                if (top) {
                    std::cout << "Клиент, заплативший больше всего: " << *top << std::endl;
                }
                else {
                    std::cout << "Нет данных о клиентах или билетах." << std::endl;
                }
                break;
            }
            case 7: {
                office->printAllFares();
                break;
            }
            case 8: {
                office->printAllPassengers();
                break;
            }
            case 9: {
                office->printAllTickets();
                break;
            }
            case 0: {
                std::cout << "Выход из программы." << std::endl;
                break;
            }
            default: {
                std::cout << "Неверный выбор. Попробуйте снова." << std::endl;
                break;
            }
            }
        }
        catch (const std::exception& e) {
            std::cerr << "Ошибка: " << e.what() << std::endl;
        }
    } while (choice != 0);

    // Уничтожаем экземпляр кассы вокзала (Singleton) при завершении программы
    TicketOffice::destroyInstance();
    return 0;
}