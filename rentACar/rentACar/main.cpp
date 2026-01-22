#include <iostream>
#include <fstream>
#include <cstring>
#include <cstdlib>
#include <windows.h>
#pragma warning(disable:4996)
using namespace std;


void clearScreen() {
#ifdef _WIN32
    system("CLS");   // Windows команда
#else
    system("clear"); // Linux / Mac команда
#endif
}

void clearCarsFile() {
    ofstream f("cars.txt");
    f.close();
}


const int MAX_CARS = 100;
const int MAX_CUSTOMERS = 100;
const int MAX_RENTALS = 100;
size_t CURRENT_YEAR = 2025;

class Car {
private:
    size_t id;
    char* brand;
    char* model;
    size_t year;
    double pricePerDay;
    bool isRented;
    void clear() {
        delete[] model;
        delete[] brand;
        model = nullptr;
        brand = nullptr;
    }
public:
    Car(size_t id_, const char* brand_, const char* model_, size_t year_, double price) : isRented(false) {
        if (strlen(brand_) > 19 || strlen(model_) > 19) {
            clearScreen();
        }
        else {
            brand = new char[strlen(brand_) + 1];
            model = new char[strlen(model_) + 1];
            strcpy(brand, brand_);
            strcpy(model, model_);
        }
        id = id_;
        year = year_;
        pricePerDay = price;
    };
    Car() : id(0), brand(nullptr), model(nullptr), year(0), pricePerDay(0.0), isRented(false) {}
    Car(const Car& other)
        : id(other.id), year(other.year), pricePerDay(other.pricePerDay), isRented(other.isRented) {

        
        if (other.brand != nullptr) {
            brand = new char[strlen(other.brand) + 1];
            strcpy(brand, other.brand);
        }
        else {
            brand = nullptr;
        }

        if (other.model != nullptr) {
            model = new char[strlen(other.model) + 1];
            strcpy(model, other.model);
        }
        else {
            model = nullptr;
        }
    }
    Car& operator=(const Car& other) {
        if (this != &other) {
            clear();  

            
            id = other.id;
            year = other.year;
            pricePerDay = other.pricePerDay;
            isRented = other.isRented;

            
            if (other.brand != nullptr) {
                brand = new char[strlen(other.brand) + 1];
                strcpy(brand, other.brand);
            }
            else {
                brand = nullptr;
            }

            
            if (other.model != nullptr) {
                model = new char[strlen(other.model) + 1];
                strcpy(model, other.model);
            }
            else {
                model = nullptr;
            }
        }
        return *this;
    }
    Car(Car&& other) noexcept
        : id(other.id), year(other.year), pricePerDay(other.pricePerDay), isRented(other.isRented),
        brand(other.brand), model(other.model)
    {
        
        other.brand = nullptr;
        other.model = nullptr;
    }
    Car& operator=(Car&& other) noexcept {
        if (this != &other) {
            clear(); 

            
            id = other.id;
            year = other.year;
            pricePerDay = other.pricePerDay;
            isRented = other.isRented;
            brand = other.brand;
            model = other.model;

            
            other.brand = nullptr;
            other.model = nullptr;
        }
        return *this;
    }


    size_t getId() {
        return id;
    }
    double getPricePerDay() {
        return pricePerDay;
    }
    char* getBrand() {
        return brand;
    }
    char* getModel() {
        return model;
    }
    size_t getYear() {
        return year;
    }
    bool getIsRented() {
        return isRented;
    }
    void changeIsRented(bool state) {
        isRented = state;
    }
    ~Car() {
        clear();
    }
};

class Customer {
private:
    size_t rentsCars;
    static size_t id_number;
    size_t id;
    char* name;
    char* phone;
    void clear() {
        delete[] name;
        delete[] phone;
        name = nullptr;
        phone = nullptr;
    }

public:
    Customer(): id(++id_number),phone(nullptr), name(nullptr),rentsCars(0) {};
    Customer(const char* _name, const char* _phone) {
        if (strlen(_name) > 29 || strlen(_phone) > 14) {
            clearScreen();
            throw runtime_error("Your name or phone are either too long or too short!");
        }
        else {
            name = new char[strlen(_name) + 1];
            phone = new char[strlen(_phone) + 1];
            strcpy(name, _name);
            strcpy(phone, _phone);
            rentsCars = 0;
        }
        id = ++id_number;
    };
    Customer(const Customer& other)
        : id(other.id), rentsCars(other.rentsCars) {


        if (other.name != nullptr) {
            name = new char[strlen(other.name) + 1];
            strcpy(name, other.name);
        }
        else {
            name = nullptr;
        }

        if (other.phone != nullptr) {
            phone = new char[strlen(other.phone) + 1];
            strcpy(phone, other.phone);
        }
        else {
            phone = nullptr;
        }
    }
    Customer& operator=(const Customer& other) {
        if (this != &other) {
            clear();


            id = other.id;
            rentsCars = other.rentsCars;

            if (other.name != nullptr) {
                name = new char[strlen(other.name) + 1];
                strcpy(name, other.name);
            }
            else {
                name = nullptr;
            }


            if (other.phone != nullptr) {
                phone = new char[strlen(other.phone) + 1];
                strcpy(phone, other.phone);
            }
            else {
                phone = nullptr;
            }
        }
        return *this;
    }
    Customer(Customer&& other) noexcept
        : id(other.id), name(other.name), phone(other.phone), rentsCars(other.rentsCars)
    {

        other.name = nullptr;
        other.phone = nullptr;
    }
    Customer& operator=(Customer&& other) noexcept {
        if (this != &other) {
            clear();

            rentsCars = other.rentsCars;
            id = other.id;
            name = other.name;
            phone = other.phone;


            other.name = nullptr;
            other.phone = nullptr;
        }
        return *this;
    }
    size_t getId() const{
        return id;
    }
   const char* getName() {
        return name;
    }
   const char* getPhone() {
        return phone;
    }
   size_t getRentsCars() {
       return rentsCars;
   }
   void addRentsCars() {
       rentsCars++;
   }
   void removeRentsCars() {
       rentsCars--;
   }
    ~Customer() {
        clear();
    }
};
size_t Customer::id_number = 0;

class Rental {
private:
    static  size_t rental_id;
    size_t rentalId;
    size_t carId;
    size_t customerId;
    size_t days;
    double totalPrice;

public:
    Rental() {};
    Rental(size_t _carId, size_t _customerId, size_t _days, double _price) {
        carId = _carId;
        customerId = _customerId;
        days = _days;
        totalPrice = _price * _days;
        rentalId = ++rental_id;
    }
    size_t getRentalId() {
        return rentalId;
    }
    size_t getDays() {
        return days;
    }
    double getPrice() {
        return totalPrice;
    }
    size_t getCustId() {
        return customerId;
    }
    size_t getCarId() {
        return carId;
    }
};
size_t Rental::rental_id = 0;

Car cars[MAX_CARS];
Customer customers[MAX_CUSTOMERS];
Rental rentals[MAX_RENTALS];

int carCount = 0;
int customerCount = 0;
int rentalCount = 0;


void addCarToFile(Car car) {
    ofstream f("cars.txt", ios::app);

    if (!f.is_open()) {
        cout << "Cant open the file" << endl;
        return;
    }

    f << car.getId() << " "
        << car.getBrand() << " "
        << car.getModel() << " "
        << car.getYear() << " "
        << car.getPricePerDay() << " "
        << car.getIsRented() << endl;

    f.close();
}
void rentCar(size_t carId, size_t custId, size_t days, double price) {
    if (rentalCount >= MAX_RENTALS) {
        cout << "Няма място за повече наеми.\n";
        return;
    }


    Rental r(carId, custId, days, price);
    rentals[rentalCount++] = r;
}
int findCarByBrandAndModel() {
    clearScreen();

    fstream f("cars.txt", ios::in | ios::out);
    if (!f.is_open()) {
        cout << "Не може да се отвори файлът!" << endl;
        return 0;
    }

    size_t id;
    char brand[20];
    char model[20];
    size_t year;
    double price;
    bool isRented;
    streampos pos;
    bool found = false;

    char searchBrand[20];
    char searchModel[20];

    cout << "Каква марка искате да е колата?" << endl << "Марка: ";
    cin.ignore();  
    cin.getline(searchBrand, 20);

    cout << "Какъв модел да е колата?" << endl << "Модел: ";
    cin.getline(searchModel, 20);
    clearScreen();

    while (f >> id >> brand >> model >> year >> price >> isRented) {
        pos = f.tellg();

        if (strcmp(brand, searchBrand) == 0 && strcmp(model, searchModel) == 0 && !isRented) {
            cout << "Намерена кола:" << endl;
            cout << "ID: " << id << endl;
            cout << "Марка: " << brand << endl;
            cout << "Модел: " << model << endl;
            cout << "Година: " << year << endl;
            cout << "Цена на ден: " << price << endl;
            cout << "Статус: " << (isRented ? "Наета" : "Свободна") << endl;
            found = true;

            cout << "\nИскате ли да наемете тази кола?\n";
            cout << "0. Да\n1. Не\nВашият избор: ";
            int c;
            cin >> c;

            if (c == 0) {
                clearScreen();
                cout << "Моля въведете клентско име: " << endl;
                cin.ignore();
                char name[30];
                cin.getline(name, 30);

                cout << "Моля въведете клентския телефонен номер: " << endl;
                char phone[15];
                cin.getline(phone, 15);

                bool customerFound = false;
                for (int i = 0; i < customerCount; i++) {
                    if (strcmp(name, customers[i].getName()) == 0 && strcmp(phone, customers[i].getPhone()) == 0) {
                        clearScreen();
                        cout << "За колко дни искате да наемете колата?" << endl;
                        size_t days;
                        cout << "Вашият избор: ";
                        cin >> days;

                        rentCar(id, customers[i].getId(), days, price);
                        customers[i].addRentsCars();
                        for (int j = 0; j < carCount; j++) {
                            if (cars[j].getId() == id) {
                                cars[j].changeIsRented(true);
                            }
                        }
                        
                        f.seekp(pos - static_cast<streamoff>(sizeof(bool)));  
                        f << 1;

                        cout << "Колата беше успешно наета!\n";
                        customerFound = true;
                        break;
                    }
                }

                if (!customerFound) {
                    clearScreen();
                    cout << "Не съществува подобно име или номер!" << endl;
                    f.close();
                    return 0;
                }

                f.close();
                return 1;
            }
            else {
                clearScreen();
                cout << "Разбрахме, няма да наемате колата.\n" << "Искате ли да потърсим друга кола покриваща вашите изискавания?\n" << "0.Да " << " 1.Не" << endl << "Избор: ";
                int y;
                cin >> y;

                if (y == 0) {
                    clearScreen();
                }
                else {
                    return 0;
                }
            }
        }
    }

    if (!found) {
        cout << "Няма свободни коли, които да съответстват на вашето описание!\n";
    }

    if (found) {
        cout << "Няма повече коли, които да съответстват на вашето търсене!" << endl;
    }

    f.close();
    return 0;
}





void addCar() {
    clearScreen();


    if (carCount >= MAX_CARS) {
        cout << "Няма място за повече коли.\n";
        return;
    }


    size_t id;
    char brand[20];
    char model[20];
    size_t year;
    double price;

    cout << "Номер на рама: ";
    cin >> id;
    cin.ignore();

    cout << "Марка: ";
    cin.getline(brand, 20);
    if (cin.fail()) {
        cout << "Въведохте твърде много символи или рамата ви включва цифри!" << endl;
        cin.clear();
        cin.ignore(1000, '\n');
        return;
    }

    cout << "(!!!Пишете моделът слято например Golf6!!!)" << endl << "Модел: ";
    cin.getline(model, 20);
    if (cin.fail()) {
        cout << "Въведохте твърде много символи!" << endl;
        cin.clear();
        cin.ignore(1000, '\n');
        return;
    }

    cout << "Година: ";
    cin >> year;

    if (year <= 2000 || year > CURRENT_YEAR) {
        clearScreen();
        cout << "The year is either not-existant or the car is too old!" << endl;
        return;
    }

    cout << "Цена на ден: ";
    cin >> price;


    Car car = Car(id, brand, model, year, price);
    cars[carCount++] = car;
    addCarToFile(car);  
    cout << "Колата е добавена успешно!\n";






}
void listCars(bool onlyAvailable) {
    clearScreen();

    ifstream f("cars.txt");

    if (!f.is_open()) {
        cout << "Не може да се отвори файлът!" << endl;
        return;
    }

    size_t id;
    char brand[20];
    char model[20];
    size_t year;
    double pricePerDay;
    bool isRented;
    size_t counterNotRented = 0;
    size_t counterRented = 0;
    while (f >> id >> brand >> model >> year >> pricePerDay >> isRented) {

        if (!isRented) {
            counterNotRented++;
        }
        if (!onlyAvailable || !isRented) {
            cout
                << brand << " " << model
                << " | " << year
                << " | " << pricePerDay << " лв/ден"
                << " | " << (isRented ? "НАЕТА" : "Свободна")
                << endl;
        }

    }
    if (onlyAvailable && counterNotRented == 0) {
        cout << "Няма свободни коли!" << endl;
    }

    f.close();
}

void addCustomer() {
    clearScreen();


    if (customerCount >= MAX_CUSTOMERS) {
        cout << "Няма място за повече клиенти.\n";
        return;
    }

    char name[30];
    char phone[15];
    cin.get();
    cout << "Име: ";
    cin.getline(name, 30);
    if (cin.fail()) {
        cout << "Въведохте твърде много символи!" << endl;
        cin.clear();
        cin.ignore(1000, '\n');
        return;
    }

    cout << "Телефон: ";
    cin.getline(phone, 15);
    if (cin.fail()) {
        cout << "Въведохте твърде много символи!" << endl;
        cin.clear();
        cin.ignore(1000, '\n');
        return;
    }




    Customer cust(name, phone);
    customers[customerCount++] = cust;
    cout << "Клиент добавен успешно!\n";
}




void listRentals() {
    clearScreen();
    for (int i = 0; i < rentalCount; i++) {

        for (int j = 0; j < carCount; j++) {
            for (int k = 0; k < customerCount; k++) {
                if (cars[j].getId() == rentals[i].getCarId() && customers[k].getId() == rentals[i].getCustId()) {
                    cout << "НАЕМ #" << rentals[i].getRentalId()
                        << " | Дни: " << rentals[i].getDays()
                        << " | Общо: " << rentals[i].getPrice() << " лв"
                        << " | Клиентско име: " << customers[k].getName() <<
                        "| Наета кола: " << cars[j].getBrand() << " " << cars[j].getModel() << endl;

                }
            }
        }
    }
}

void removeCar() {
    clearScreen();

    if (carCount == 0) {
        cout << "Няма коли за изтриване.\n";
        return;
    }

    cout << "Въведете ID на колата за изтриване: ";
    size_t id;
    cin >> id;

    bool found = false;
    for (int i = 0; i < carCount; ++i) {
        if (cars[i].getId() == id) {
            if (cars[i].getIsRented()) {
                clearScreen();
                cout << "Колата не може да бъде изтрита, защото в момента е наета!" << endl;
                return;
            }
            else {
            for (int j = i; j < carCount - 1; ++j) {
                cars[j] = std::move(cars[j + 1]);
            }
            carCount--;
            found = true;
            break;
            }
        }
    }

    if (found) {
        
        ofstream f("cars.txt");
        if (!f.is_open()) {
            cout << "Грешка при отваряне на файла!\n";
            return;
        }

        for (int i = 0; i < carCount; ++i) {
            f << cars[i].getId() << " "
                << cars[i].getBrand() << " "
                << cars[i].getModel() << " "
                << cars[i].getYear() << " "
                << cars[i].getPricePerDay() << " "
                << cars[i].getIsRented() << endl;
        }
        f.close();

        cout << "Колата беше успешно изтрита!\n";
    }
    else {
        cout << "Не е намерена кола с това ID!\n";
    }
}
void removeCustomer() {
    clearScreen();

    if (customerCount == 0) {
        cout << "Няма клиенти за изтриване.\n";
        return;
    }

    cout << "Въведете име на клиента за изтриване: ";
    char name[30];
    cin.ignore();
    cin.getline(name, 30);

    cout << "Въведете телефон на клиента за изтриване: ";
    char phone[15];
    cin.getline(phone, 15);

    for (int i = 0; i < customerCount; ++i) {
        if (strcmp(customers[i].getName(), name) == 0 && strcmp(customers[i].getPhone(), phone) == 0) {
            
            if (customers[i].getRentsCars() != 0) {
                cout << "Не можем да изтрием клента, защото в момента е наел кола!" << endl;
                return;
            }
            else {
                for (int j = i; j < customerCount - 1; ++j) {
                    customers[j] = std::move(customers[j + 1]);
                }
                customerCount--;
                clearScreen();
                cout << "Клиентът беше успешно изтрит!\n";
                return;
            }
        }
    }

    cout << "Не е намерен клиент с тези данни!\n";
}
void cancelRent() {
    clearScreen();

    char name[30];
    char phone[15];

    cout << "Въведете клиентско име и номер!" << endl;
    cout << "Име: ";
    cin.ignore();
    cin.getline(name, 30);

    cout << "Телефон: ";
    cin.getline(phone, 15);

    
    int customerIndex = -1;
    for (int i = 0; i < customerCount; i++) {
        if (strcmp(customers[i].getName(), name) == 0 && strcmp(customers[i].getPhone(), phone) == 0) {
            customerIndex = i;
            break;
        }
    }

    if (customerIndex == -1) {
        clearScreen();
        cout << "Клиентът не е намерен!" << endl;
        return;
    }

    
    bool foundRental = false;
    int shownIndexes[MAX_RENTALS];
    int shownCount = 0;
    clearScreen();
    cout << "Коли наети от " << customers[customerIndex].getName() << ":" << endl;

    for (int i = 0; i < rentalCount; i++) {
        if (rentals[i].getCustId() == customers[customerIndex].getId()) {
            for (int j = 0; j < carCount; j++) {
                if (cars[j].getId() == rentals[i].getCarId()) {
                    cout << shownCount + 1 << ". "
                        << cars[j].getBrand() << " " << cars[j].getModel()
                        << " | Дни: " << rentals[i].getDays()
                        << " | Общо: " << rentals[i].getPrice() << " лв" << endl;

                    shownIndexes[shownCount++] = i;
                    foundRental = true;
                }
            }
        }
    }

    if (!foundRental) {
        clearScreen();
        cout << "Този клиент няма активни наеми!" << endl;
        return;
    }

    cout << "Въведете номера на колата, която искате да освободите (0 за отказ): ";
    int choice;
    cin >> choice;

    if (choice < 0 || choice > shownCount) {
        clearScreen();
        cout << "Отказ!" << endl;
        return;
    }

    int rentalToCancel = shownIndexes[choice - 1];
    size_t carIdToFree = rentals[rentalToCancel].getCarId();

    
    for (int j = 0; j < carCount; j++) {
        if (cars[j].getId() == carIdToFree) {
            cars[j].changeIsRented(false);
            break;
        }
    }

    
    customers[customerIndex].removeRentsCars();


    for (int i = rentalToCancel; i < rentalCount - 1; i++) {
        rentals[i] = rentals[i + 1];
    }
    rentalCount--;

    
    fstream f("cars.txt", ios::in | ios::out);
    if (!f.is_open()) {
        cout << "Не може да се отвори файлът cars.txt!" << endl;
        return;
    }

    size_t id;
    char brand[20];
    char model[20];
    size_t year;
    double price;
    bool isRented;
    streampos pos;

    while (f >> id >> brand >> model >> year >> price >> isRented) {
        pos = f.tellg();

        if (id == carIdToFree) {
            f.seekp(pos - static_cast<streamoff>(sizeof(bool)));
            f << 0;
            break;
        }
    }

    f.close();

    clearScreen();
    cout << "Наемът е успешно прекратен и колата е освободена!" << endl;
}

void menu() {
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);

    int choice;
    do {
        system("CLS");
        cout << "\n--- Car Rental System ---\n";
        cout << "1. Добави кола\n";
        cout << "2. Покажи всички коли\n";
        cout << "3. Покажи свободни коли\n";
        cout << "4. Добави клиент\n";
        cout << "5. Наеми кола\n";
        cout << "6. Покажи наеми\n";
        cout << "7. Изтрий клиент\n";  
        cout << "8. Изтрий кола\n";  
        cout << "9. Прекрати наем\n";
        cout << "0. Изход\n";
        cout << "Избор: ";
        cin >> choice;

        switch (choice) {
        case 1: addCar(); break;
        case 2: listCars(false); break;
        case 3: listCars(true); break;
        case 4: addCustomer(); break;
        case 5: findCarByBrandAndModel(); break;
        case 6: listRentals(); break;
        case 7: removeCustomer(); break;
        case 8: removeCar(); break;
        case 9: cancelRent(); break;
        case 0: clearScreen();  cout << "Довиждане!\n"; break;
        default: cout << "Невалиден избор.\n";
        }

        system("pause");
    } while (choice != 0);
}


int main() {
    clearCarsFile();
    menu();
    return 0;
}


