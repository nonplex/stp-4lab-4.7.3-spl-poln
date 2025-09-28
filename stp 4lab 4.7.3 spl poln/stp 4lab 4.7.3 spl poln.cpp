#include <iostream>
#include <cstring>
#include <stdexcept>
#include <iomanip>

using namespace std;

// по зд: Вспомогательный класс - Номер в гостинице
class HotelRoom {
private:
    int area;           // Площадь номера
    double pricePerDay; // Стоимость проживания в сутки

public:
    // по зд: Конструктор по умолчанию
    HotelRoom() : area(0), pricePerDay(0) {}

    // по зд: Конструктор с параметрами
    HotelRoom(int roomArea, double roomPrice) : area(roomArea), pricePerDay(roomPrice) {}

    // по зд: Метод инициализации
    void Init(int roomArea, double roomPrice);

    // по зд: Ввод с клавиатуры
    void Read();

    // по зд: Вывод на экран
    void Display();

    // по зд: Метод вычисления привлекательности для экономных туристов
    double CalculateAttractiveness();

    // Геттеры для доступа к полям
    int getArea() { return area; }
    double getPricePerDay() { return pricePerDay; }
};

// по зд: Основной класс - Гостиница
class Hotel {
private:
    HotelRoom* room1;    // Первый номер (указатель)
    HotelRoom* room2;    // Второй номер (указатель) 
    HotelRoom* room3;    // Третий номер (указатель)
    int seasonDuration; // Длительность туристского сезона
    char* name;         // Название гостиницы (динамический массив char)

public:
    // по зд: Конструктор по умолчанию
    Hotel();

    // по зд: Конструктор с параметрами
    Hotel(char* hotelName, int duration, HotelRoom* r1, HotelRoom* r2, HotelRoom* r3);

    // по зд: Конструктор копирования с МЕЛКИМ копированием
    Hotel(const Hotel& other);

    // по зд: Конструктор копирования с ГЛУБОКИМ копированием
    Hotel(const Hotel& other, bool deepCopy);

    // по зд: Деструктор
    ~Hotel();

    // по зд: Метод инициализации
    void Init(char* hotelName, int duration, HotelRoom* r1, HotelRoom* r2, HotelRoom* r3);

    // по зд: Ввод с клавиатуры
    void Read();

    // по зд: Вывод на экран
    void Display();

    // по зд: Метод вычисления общего ожидаемого дохода
    double CalculateTotalIncome();

    // по зд: Метод определения самого привлекательного номера
    HotelRoom* getMostAttractiveRoom();

    // Геттер для названия гостиницы
    char* getName() { return name; }

    // по зд: Метод для изменения имени (для демонстрации)
    void setName(char* newName);

    // по зд: Метод для демонстрации работы копирования
    void demonstrateCopyBehavior(const Hotel& copy);
};

// Реализация методов класса HotelRoom

// по зд: Инициализация номера гостиницы
void HotelRoom::Init(int roomArea, double roomPrice) {
    if (roomArea <= 0) {
        throw invalid_argument("Площадь номера должна быть положительной");
    }
    if (roomPrice <= 0) {
        throw invalid_argument("Стоимость проживания должна быть положительной");
    }
    area = roomArea;
    pricePerDay = roomPrice;
}

// по зд: Ввод данных номера с клавиатуры
void HotelRoom::Read() {
    cout << "Введите площадь номера (кв.м): ";
    cin >> area;

    if (area <= 0) {
        throw invalid_argument("Площадь номера должна быть положительной");
    }

    cout << "Введите стоимость проживания в сутки: ";
    cin >> pricePerDay;

    if (pricePerDay <= 0) {
        throw invalid_argument("Стоимость проживания должна быть положительной");
    }
}

// по зд: Вывод информации о номере
void HotelRoom::Display() {
    cout << "Площадь: " << area << " кв.м" << endl;
    cout << "Стоимость в сутки: " << fixed << setprecision(2) << pricePerDay << " руб." << endl;
    cout << "Привлекательность: " << CalculateAttractiveness() << " руб./кв.м" << endl;
}

// по зд: Вычисление привлекательности (отношение цены к площади)
double HotelRoom::CalculateAttractiveness() {
    if (area == 0) {
        throw invalid_argument("Деление на ноль: площадь номера не может быть нулевой");
    }
    return pricePerDay / area;
}

// по зд: Безопасная функция копирования строки
void safeStringCopy(char* dest, const char* src, size_t destSize) {
    if (dest == nullptr || src == nullptr || destSize == 0) {
        return;
    }

    size_t i;
    for (i = 0; i < destSize - 1 && src[i] != '\0'; i++) {
        dest[i] = src[i];
    }
    dest[i] = '\0';
}

// Реализация методов класса Hotel

// по зд: Конструктор по умолчанию
Hotel::Hotel() : room1(nullptr), room2(nullptr), room3(nullptr), seasonDuration(0), name(nullptr) {}

// по зд: Конструктор с параметрами
Hotel::Hotel(char* hotelName, int duration, HotelRoom* r1, HotelRoom* r2, HotelRoom* r3) {
    Init(hotelName, duration, r1, r2, r3);
}

// по зд: Конструктор копирования с МЕЛКИМ копированием
Hotel::Hotel(const Hotel& other) {
    // по зд: Мелкое копирование - копируем только указатели, а не объекты
    cout << "=== Вызов конструктора копирования (МЕЛКОЕ копирование) ===" << endl;

    seasonDuration = other.seasonDuration;

    // по зд: Копируем указатели (мелкое копирование)
    room1 = other.room1;
    room2 = other.room2;
    room3 = other.room3;

    // по зд: Копируем имя (безопасное копирование)
    if (other.name != nullptr) {
        name = new char[strlen(other.name) + 1];
        safeStringCopy(name, other.name, strlen(other.name) + 1);
    }
    else {
        name = nullptr;
    }
}

// по зд: Конструктор копирования с ГЛУБОКИМ копированием
Hotel::Hotel(const Hotel& other, bool deepCopy) {
    // по зд: Глубокое копирование - создаем новые объекты
    cout << "=== Вызов конструктора копирования (ГЛУБОКОЕ копирование) ===" << endl;

    seasonDuration = other.seasonDuration;

    // по зд: Глубокое копирование номеров - создаем новые объекты
    if (other.room1 != nullptr) {
        room1 = new HotelRoom(other.room1->getArea(), other.room1->getPricePerDay());
    }
    else {
        room1 = nullptr;
    }

    if (other.room2 != nullptr) {
        room2 = new HotelRoom(other.room2->getArea(), other.room2->getPricePerDay());
    }
    else {
        room2 = nullptr;
    }

    if (other.room3 != nullptr) {
        room3 = new HotelRoom(other.room3->getArea(), other.room3->getPricePerDay());
    }
    else {
        room3 = nullptr;
    }

    // по зд: Глубокое копирование имени
    if (other.name != nullptr) {
        name = new char[strlen(other.name) + 1];
        safeStringCopy(name, other.name, strlen(other.name) + 1);
    }
    else {
        name = nullptr;
    }
}

// по зд: Деструктор
Hotel::~Hotel() {
    // по зд: Удаляем только name, так как при мелком копировании
    // rooms могут использоваться другими объектами
    // В реальном коде нужно использовать умные указатели или
    // отслеживать владение объектами
    delete[] name;
    // по зд: Номера не удаляем, чтобы избежать двойного удаления
    // при мелком копировании
}

// по зд: Инициализация гостиницы
void Hotel::Init(char* hotelName, int duration, HotelRoom* r1, HotelRoom* r2, HotelRoom* r3) {
    if (hotelName == nullptr) {
        throw invalid_argument("Название гостиницы не может быть nullptr");
    }

    size_t nameLength = strlen(hotelName);
    if (nameLength >= 100) {
        throw invalid_argument("Название гостиницы слишком длинное");
    }
    if (duration <= 0) {
        throw invalid_argument("Длительность сезона должна быть положительной");
    }

    // по зд: Выделение памяти для имени
    if (name != nullptr) {
        delete[] name;
    }
    name = new char[nameLength + 1];
    safeStringCopy(name, hotelName, nameLength + 1);

    seasonDuration = duration;
    room1 = r1;
    room2 = r2;
    room3 = r3;
}

// по зд: Ввод данных гостиницы с клавиатуры
void Hotel::Read() {
    char buffer[100];
    cout << "Введите название гостиницы: ";
    cin.ignore();
    cin.getline(buffer, 100);

    // по зд: Освобождаем старую память при повторном вводе
    if (name != nullptr) {
        delete[] name;
    }
    name = new char[strlen(buffer) + 1];
    safeStringCopy(name, buffer, strlen(buffer) + 1);

    cout << "Введите длительность туристского сезона (дней): ";
    cin >> seasonDuration;

    if (seasonDuration <= 0) {
        throw invalid_argument("Длительность сезона должна быть положительной");
    }

    // по зд: Создаем новые объекты номеров
    room1 = new HotelRoom();
    room2 = new HotelRoom();
    room3 = new HotelRoom();

    cout << "\n=== Ввод данных для номера 1 ===" << endl;
    room1->Read();

    cout << "\n=== Ввод данных для номера 2 ===" << endl;
    room2->Read();

    cout << "\n=== Ввод данных для номера 3 ===" << endl;
    room3->Read();
}

// по зд: Вывод информации о гостинице
void Hotel::Display() {
    cout << "\n=== Гостиница: " << (name != nullptr ? name : "Неизвестно") << " ===" << endl;
    cout << "Длительность сезона: " << seasonDuration << " дней" << endl;
    cout << "Адрес объекта: " << this << endl;

    cout << "\n--- Номер 1 (адрес: " << room1 << ") ---" << endl;
    if (room1 != nullptr) {
        room1->Display();
    }
    else {
        cout << "Номер не инициализирован" << endl;
    }

    cout << "\n--- Номер 2 (адрес: " << room2 << ") ---" << endl;
    if (room2 != nullptr) {
        room2->Display();
    }
    else {
        cout << "Номер не инициализирован" << endl;
    }

    cout << "\n--- Номер 3 (адрес: " << room3 << ") ---" << endl;
    if (room3 != nullptr) {
        room3->Display();
    }
    else {
        cout << "Номер не инициализирован" << endl;
    }
}

// по зд: Вычисление общего дохода (стоимость × длительность сезона)
double Hotel::CalculateTotalIncome() {
    double total = 0;
    if (room1 != nullptr) {
        total += room1->getPricePerDay() * seasonDuration;
    }
    if (room2 != nullptr) {
        total += room2->getPricePerDay() * seasonDuration;
    }
    if (room3 != nullptr) {
        total += room3->getPricePerDay() * seasonDuration;
    }
    return total;
}

// по зд: Определение самого привлекательного номера
HotelRoom* Hotel::getMostAttractiveRoom() {
    if (room1 == nullptr || room2 == nullptr || room3 == nullptr) {
        throw invalid_argument("Не все номера инициализированы");
    }

    double attr1 = room1->CalculateAttractiveness();
    double attr2 = room2->CalculateAttractiveness();
    double attr3 = room3->CalculateAttractiveness();

    if (attr1 <= attr2 && attr1 <= attr3) {
        return room1; // Самый низкий коэффициент - самый привлекательный
    }
    else if (attr2 <= attr1 && attr2 <= attr3) {
        return room2;
    }
    else {
        return room3;
    }
}

// по зд: Метод для изменения имени
void Hotel::setName(char* newName) {
    if (newName == nullptr) return;

    if (name != nullptr) {
        delete[] name;
    }
    size_t nameLength = strlen(newName);
    name = new char[nameLength + 1];
    safeStringCopy(name, newName, nameLength + 1);
}

// по зд: Метод для демонстрации работы копирования
void Hotel::demonstrateCopyBehavior(const Hotel& copy) {
    cout << "\n=== Демонстрация поведения копирования ===" << endl;
    cout << "Оригинал - название: " << (name != nullptr ? name : "null") << " (адрес: " << (void*)name << ")" << endl;
    cout << "Копия - название: " << (copy.name != nullptr ? copy.name : "null") << " (адрес: " << (void*)copy.name << ")" << endl;
    cout << "room1 оригинала: " << room1 << endl;
    cout << "room1 копии: " << copy.room1 << endl;
    cout << "room2 оригинала: " << room2 << endl;
    cout << "room2 копии: " << copy.room2 << endl;
    cout << "room3 оригинала: " << room3 << endl;
    cout << "room3 копии: " << copy.room3 << endl;
}

// по зд: Функция для демонстрации проблемы мелкого копирования
void demonstrateShallowCopyProblem() {
    cout << "\n\n=== ПРОБЛЕМА МЕЛКОГО КОПИРОВАНИЯ ===" << endl;

    // по зд: Создаем исходный объект
    HotelRoom* room1 = new HotelRoom(20, 2000);
    HotelRoom* room2 = new HotelRoom(30, 3000);
    HotelRoom* room3 = new HotelRoom(25, 2500);

    Hotel original;
    char name[] = "Оригинал";
    original.Init(name, 100, room1, room2, room3);

    cout << "Оригинальный объект:" << endl;
    original.Display();

    // по зд: Создаем копию (мелкое копирование)
    Hotel shallowCopy = original;

    cout << "\nКопия (мелкое копирование):" << endl;
    shallowCopy.Display();

    // по зд: Показываем проблему
    cout << "\n--- Проблема мелкого копирования ---" << endl;
    original.demonstrateCopyBehavior(shallowCopy);
    cout << "Оба объекта используют одни и те же номера (одинаковые адреса)!" << endl;
    cout << "Если изменить номер в одном объекте, он изменится и в другом." << endl;
}

// по зд: Функция для демонстрации глубокого копирования
void demonstrateDeepCopySolution() {
    cout << "\n\n=== РЕШЕНИЕ: ГЛУБОКОЕ КОПИРОВАНИЕ ===" << endl;

    // по зд: Создаем исходный объект
    HotelRoom* room1 = new HotelRoom(20, 2000);
    HotelRoom* room2 = new HotelRoom(30, 3000);
    HotelRoom* room3 = new HotelRoom(25, 2500);

    Hotel original;
    char name[] = "Оригинал для глубокого копирования";
    original.Init(name, 100, room1, room2, room3);

    cout << "Оригинальный объект:" << endl;
    original.Display();

    // по зд: Создаем копию с ГЛУБОКИМ копированием
    Hotel deepCopy(original, true);

    cout << "\nКопия (глубокое копирование):" << endl;
    deepCopy.Display();

    // по зд: Показываем преимущество
    cout << "\n--- Преимущество глубокого копирования ---" << endl;
    original.demonstrateCopyBehavior(deepCopy);
    cout << "Объекты имеют РАЗНЫЕ адреса номеров - они независимы!" << endl;
    cout << "Изменение в одном объекте НЕ повлияет на другой." << endl;
}

// по зд: Функция для демонстрации разницы между мелким и глубоким копированием
void demonstrateCopyDifference() {
    cout << "\n\n=== СРАВНЕНИЕ МЕЛКОГО И ГЛУБОКОГО КОПИРОВАНИЯ ===" << endl;

    HotelRoom* room1 = new HotelRoom(15, 1500);
    HotelRoom* room2 = new HotelRoom(25, 2200);
    HotelRoom* room3 = new HotelRoom(35, 2800);

    Hotel original;
    char name[] = "Тестовая гостиница";
    original.Init(name, 50, room1, room2, room3);

    cout << "Оригинальный объект:" << endl;
    original.Display();

    // по зд: Мелкое копирование
    cout << "\n--- МЕЛКОЕ копирование ---" << endl;
    Hotel shallowCopy(original);
    original.demonstrateCopyBehavior(shallowCopy);

    // по зд: Глубокое копирование  
    cout << "\n--- ГЛУБОКОЕ копирование ---" << endl;
    Hotel deepCopy(original, true);
    original.demonstrateCopyBehavior(deepCopy);

    cout << "\n=== ВЫВОД ===" << endl;
    cout << "Мелкое копирование: одинаковые адреса номеров -> ОБЩИЕ объекты" << endl;
    cout << "Глубокое копирование: разные адреса номеров -> НЕЗАВИСИМЫЕ объекты" << endl;
}

int main() {
    // по зд: Русская локализация для поддержки кириллицы
    setlocale(LC_ALL, "Russian");

    try {
        // по зд: Демонстрация работы с указателями
        cout << "--- Тестирование класса HotelRoom ---" << endl;
        HotelRoom* testRoom = new HotelRoom(25, 2500.0);
        cout << "Тестовый номер:" << endl;
        testRoom->Display();
        cout << endl;

        // по зд: Создание трех номеров для гостиницы через указатели
        HotelRoom* room1 = new HotelRoom();
        HotelRoom* room2 = new HotelRoom();
        HotelRoom* room3 = new HotelRoom();

        cout << "--- Создание номеров для гостиницы ---" << endl;
        cout << "Номер 1:" << endl;
        room1->Read();

        cout << "\nНомер 2:" << endl;
        room2->Read();

        cout << "\nНомер 3:" << endl;
        room3->Read();

        // по зд: Создание гостиницы с инициализацией через указатель
        Hotel* myHotel = new Hotel(); // по зд: Использование указателя на основной класс
        char hotelName[] = "Солнечная";
        myHotel->Init(hotelName, 90, room1, room2, room3);

        // по зд: Вывод информации о гостинице
        myHotel->Display();

        // по зд: Демонстрация мелкого копирования
        cout << "\n\n=== ДЕМОНСТРАЦИЯ МЕЛКОГО КОПИРОВАНИЯ ===" << endl;
        Hotel hotelCopy(*myHotel); // по зд: Вызов конструктора копирования

        cout << "\nОригинальная гостиница:" << endl;
        myHotel->Display();

        cout << "\nКопия гостиницы (мелкое копирование):" << endl;
        hotelCopy.Display();

        // по зд: Демонстрация проблемы мелкого копирования
        myHotel->demonstrateCopyBehavior(hotelCopy);

        cout << "\nПРОБЛЕМА: При мелком копировании оба объекта используют одни и те же номера!" << endl;
        cout << "Изменение в одном объекте повлияет на другой." << endl;

        // по зд: Вывод дохода и самого привлекательного номера
        cout << "\nОбщий ожидаемый доход гостиницы '" << myHotel->getName() << "': "
            << fixed << setprecision(2) << myHotel->CalculateTotalIncome() << " руб." << endl;

        HotelRoom* bestRoom = myHotel->getMostAttractiveRoom();
        cout << "Самый привлекательный номер: " << endl;
        bestRoom->Display();

        // по зд: Демонстрация ввода всей гостиницы с клавиатуры
        cout << "\n\n=== Создание новой гостиницы через ввод ===" << endl;
        Hotel* newHotel = new Hotel();
        newHotel->Read();
        newHotel->Display();

        // по зд: Вывод дохода и самого привлекательного номера для новой гостиницы
        cout << "\nОбщий ожидаемый доход гостиницы '" << newHotel->getName() << "': "
            << fixed << setprecision(2) << newHotel->CalculateTotalIncome() << " руб." << endl;

        HotelRoom* bestRoomNew = newHotel->getMostAttractiveRoom();
        cout << "Самый привлекательный номер: " << endl;
        bestRoomNew->Display();

        // по зд: Демонстрация проблемы мелкого копирования
        demonstrateShallowCopyProblem();

        // по зд: Демонстрация решения через глубокое копирование
        demonstrateDeepCopySolution();

        // по зд: Сравнение обоих подходов
        demonstrateCopyDifference();

        // по зд: Очистка памяти
        delete testRoom;
        delete myHotel;
        delete newHotel;

    }
    catch (exception& e) {
        cout << "Ошибка: " << e.what() << endl;
        return 1;
    }

    return 0;
}