/**
 * @file main.cpp
 * @brief Курсова робота: Об'єктно-орієнтована CRM-система для обліку клієнтської бази
 * @author Токарєв С.О.
 * @date 2024
 * @version 5.0
 */

#define _CRT_SECURE_NO_WARNINGS

#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <sstream>
#include <memory>
#include <algorithm>
#include <limits>
#include <iomanip>
#include <ctime>
#include <windows.h>
#include <cctype>

using namespace std;

const string FILE_NAME = "clients.csv";

// Функція для перетворення рядка в нижній регістр
string toLower(const string& str) {
    string result = str;
    for (char& c : result) {
        c = tolower(static_cast<unsigned char>(c));
    }
    return result;
}

// Функція для перевірки чи містить рядок підрядок (регістронезалежно)
bool containsIgnoreCase(const string& str, const string& substr) {
    if (substr.empty()) return true;
    string lowerStr = toLower(str);
    string lowerSubstr = toLower(substr);
    return lowerStr.find(lowerSubstr) != string::npos;
}

string getCurrentDate() {
    time_t now = time(0);
    tm ltm;
    localtime_s(&ltm, &now);
    stringstream ss;
    ss << setw(2) << setfill('0') << ltm.tm_mday << "."
        << setw(2) << setfill('0') << 1 + ltm.tm_mon << "."
        << 1900 + ltm.tm_year;
    return ss.str();
}

static void clearInput() {
    cin.clear();
    cin.ignore((numeric_limits<streamsize>::max)(), '\n');
}

bool isValidDate(const string& date) {
    if (date.length() != 10) return false;
    if (date[2] != '.' || date[5] != '.') return false;
    try {
        int day = stoi(date.substr(0, 2));
        int month = stoi(date.substr(3, 2));
        int year = stoi(date.substr(6, 4));
        if (year < 2000 || year > 2100) return false;
        if (month < 1 || month > 12) return false;
        if (day < 1 || day > 31) return false;
        if (month == 2 && day > 29) return false;
        if ((month == 4 || month == 6 || month == 9 || month == 11) && day > 30) return false;
        return true;
    }
    catch (...) { return false; }
}


// ======================================================================
// 1. АБСТРАКТНИЙ БАЗОВИЙ КЛАС PERSON
// ======================================================================

class Person {
protected:
    string name;
    string phone;
    string email;

public:
    Person() : name(""), phone(""), email("") {}
    Person(const string& name, const string& phone, const string& email)
        : name(name), phone(phone), email(email) {
    }
    virtual ~Person() = default;

    string getName() const { return name; }
    string getPhone() const { return phone; }
    string getEmail() const { return email; }

    void setName(const string& n) {
        if (n.empty()) {
            cerr << "[Помилка] Ім'я не може бути порожнім.\n";
            return;
        }
        name = n;
    }

    void setPhone(const string& p) {
        if (p.size() < 7) {
            cerr << "[Помилка] Невірний номер телефону (мін. 7 символів).\n";
            return;
        }
        phone = p;
    }

    void setEmail(const string& e) {
        if (e.find('@') == string::npos) {
            cerr << "[Помилка] Невірний email (відсутній символ '@').\n";
            return;
        }
        email = e;
    }

    virtual void display() const = 0;
    virtual void input() = 0;
    virtual string serialize() const = 0;
    virtual void deserialize(const string& line) = 0;
    virtual string getType() const = 0;
    virtual int getId() const { return -1; }
};


// ======================================================================
// 2. КЛАС CLIENT (ЗВИЧАЙНИЙ КЛІЄНТ)
// ======================================================================

class Client : public Person {
protected:
    int id;
    string registrationDate;

public:
    Client() : Person(), id(0), registrationDate("") {}
    Client(int id, const string& name, const string& phone,
        const string& email, const string& registrationDate)
        : Person(name, phone, email), id(id), registrationDate(registrationDate) {
    }
    virtual ~Client() = default;

    int getId() const override { return id; }
    string getRegistrationDate() const { return registrationDate; }
    string getType() const override { return "КЛІЄНТ"; }

    void setId(int newId) {
        if (newId <= 0) {
            cerr << "[Помилка] ID має бути додатнім числом.\n";
            return;
        }
        id = newId;
    }

    void setRegistrationDate(const string& date) {
        if (isValidDate(date)) registrationDate = date;
        else cerr << "[Помилка] Невірний формат дати.\n";
    }

    void display() const override {
        cout << "+--------------------------------------------------------------------+\n";
        cout << "| КЛІЄНТ                                                             |\n";
        cout << "+--------------------------------------------------------------------+\n";
        cout << "| ID         : " << left << setw(56) << id << "|\n";
        cout << "| Ім'я       : " << left << setw(56) << name << "|\n";
        cout << "| Телефон    : " << left << setw(56) << phone << "|\n";
        cout << "| Email      : " << left << setw(56) << email << "|\n";
        cout << "| Зареєстр.  : " << left << setw(56) << registrationDate << "|\n";
        cout << "+--------------------------------------------------------------------+\n";
    }

    void input() override {
        cout << "  Ім'я                  : "; getline(cin, name);
        cout << "  Телефон               : "; getline(cin, phone);
        cout << "  Email                 : "; getline(cin, email);
        cout << "  Дата реєстрації (ДД.ММ.РРРР): ";
        getline(cin, registrationDate);
        if (!isValidDate(registrationDate)) {
            registrationDate = getCurrentDate();
            cout << "  Встановлено поточну дату: " << registrationDate << "\n";
        }
    }

    string serialize() const override {
        ostringstream oss;
        oss << getType() << ";" << id << ";" << name << ";"
            << phone << ";" << email << ";" << registrationDate;
        return oss.str();
    }

    void deserialize(const string& line) override {
        istringstream iss(line);
        string token;
        getline(iss, token, ';');
        getline(iss, token, ';'); id = stoi(token);
        getline(iss, name, ';');
        getline(iss, phone, ';');
        getline(iss, email, ';');
        getline(iss, registrationDate);
    }
};


// ======================================================================
// 3. КЛАС VIPCLIENT (VIP-КЛІЄНТ)
// ======================================================================

class VIPClient : public Client {
private:
    double discount;
    string level;
    double bonusPoints;
    string personalManager;
    string birthday;

public:
    VIPClient() : Client(), discount(0.0), level(""), bonusPoints(0.0), personalManager(""), birthday("") {}
    VIPClient(int id, const string& name, const string& phone, const string& email,
        const string& registrationDate, double discount, const string& level,
        double bonusPoints, const string& personalManager, const string& birthday)
        : Client(id, name, phone, email, registrationDate), discount(discount), level(level),
        bonusPoints(bonusPoints), personalManager(personalManager), birthday(birthday) {
    }

    double getDiscount() const { return discount; }
    string getLevel() const { return level; }
    double getBonusPoints() const { return bonusPoints; }
    string getPersonalManager() const { return personalManager; }
    string getBirthday() const { return birthday; }
    string getType() const override { return "VIP"; }

    void setDiscount(double d) {
        if (d < 0.0 || d > 100.0) {
            cerr << "[Помилка] Знижка має бути в межах 0-100%.\n";
            return;
        }
        discount = d;
    }
    void setLevel(const string& l) { level = l; }
    void setBonusPoints(double bp) { bonusPoints = bp; }
    void setPersonalManager(const string& pm) { personalManager = pm; }
    void setBirthday(const string& bd) { birthday = bd; }

    void display() const override {
        cout << "+--------------------------------------------------------------------+\n";
        cout << "| VIP КЛІЄНТ                                                         |\n";
        cout << "+--------------------------------------------------------------------+\n";
        cout << "| ID              : " << left << setw(50) << id << "|\n";
        cout << "| Ім'я            : " << left << setw(50) << name << "|\n";
        cout << "| Телефон         : " << left << setw(50) << phone << "|\n";
        cout << "| Email           : " << left << setw(50) << email << "|\n";
        cout << "| Зареєстр.       : " << left << setw(50) << registrationDate << "|\n";
        cout << "| Знижка          : " << left << setw(50) << to_string(discount) + "%" << "|\n";
        cout << "| VIP рівень      : " << left << setw(50) << level << "|\n";
        cout << "| Бонусні бали    : " << left << setw(50) << to_string(bonusPoints) << "|\n";
        cout << "| Персональний    : " << left << setw(50) << personalManager << "|\n";
        cout << "| менеджер        : " << left << setw(50) << "" << "|\n";
        cout << "| Дата народження : " << left << setw(50) << birthday << "|\n";
        cout << "+--------------------------------------------------------------------+\n";
    }

    void input() override {
        Client::input();
        cout << "  Знижка (%)                 : "; cin >> discount; cin.ignore();
        cout << "  VIP рівень (Gold/Platinum/Diamond): ";
        getline(cin, level);
        cout << "  Бонусні бали               : "; cin >> bonusPoints; cin.ignore();
        cout << "  Персональний менеджер      : "; getline(cin, personalManager);
        cout << "  Дата народження (ДД.ММ.РРРР): "; getline(cin, birthday);
    }

    string serialize() const override {
        ostringstream oss;
        oss << Client::serialize() << ";" << discount << ";" << level << ";"
            << bonusPoints << ";" << personalManager << ";" << birthday;
        return oss.str();
    }

    void deserialize(const string& line) override {
        istringstream iss(line);
        string token;
        getline(iss, token, ';');
        getline(iss, token, ';'); id = stoi(token);
        getline(iss, name, ';');
        getline(iss, phone, ';');
        getline(iss, email, ';');
        getline(iss, registrationDate, ';');
        getline(iss, token, ';'); discount = stod(token);
        getline(iss, level, ';');
        getline(iss, token, ';'); bonusPoints = stod(token);
        getline(iss, personalManager, ';');
        getline(iss, birthday);
    }
};


// ======================================================================
// 4. КЛАС CORPORATECLIENT (КОРПОРАТИВНИЙ КЛІЄНТ)
// ======================================================================

class CorporateClient : public Client {
private:
    string companyName;
    string companyID;
    string contactPerson;
    string contractNumber;
    string contractDate;
    double creditLimit;

public:
    CorporateClient() : Client(), companyName(""), companyID(""), contactPerson(""),
        contractNumber(""), contractDate(""), creditLimit(0.0) {
    }
    CorporateClient(int id, const string& name, const string& phone, const string& email,
        const string& registrationDate, const string& companyName, const string& companyID,
        const string& contactPerson, const string& contractNumber, const string& contractDate,
        double creditLimit)
        : Client(id, name, phone, email, registrationDate), companyName(companyName),
        companyID(companyID), contactPerson(contactPerson), contractNumber(contractNumber),
        contractDate(contractDate), creditLimit(creditLimit) {
    }

    string getCompanyName() const { return companyName; }
    string getCompanyID() const { return companyID; }
    string getContactPerson() const { return contactPerson; }
    string getContractNumber() const { return contractNumber; }
    string getContractDate() const { return contractDate; }
    double getCreditLimit() const { return creditLimit; }
    string getType() const override { return "КОРПОРАТИВНИЙ"; }

    void setCompanyName(const string& n) { companyName = n; }
    void setCompanyID(const string& cid) { companyID = cid; }
    void setContactPerson(const string& cp) { contactPerson = cp; }
    void setContractNumber(const string& cn) { contractNumber = cn; }
    void setContractDate(const string& cd) { contractDate = cd; }
    void setCreditLimit(double cl) { creditLimit = cl; }

    void display() const override {
        cout << "+--------------------------------------------------------------------+\n";
        cout << "| КОРПОРАТИВНИЙ КЛІЄНТ                                              |\n";
        cout << "+--------------------------------------------------------------------+\n";
        cout << "| ID                 : " << left << setw(44) << id << "|\n";
        cout << "| Контактна особа    : " << left << setw(44) << name << "|\n";
        cout << "| Телефон            : " << left << setw(44) << phone << "|\n";
        cout << "| Email              : " << left << setw(44) << email << "|\n";
        cout << "| Зареєстр.          : " << left << setw(44) << registrationDate << "|\n";
        cout << "| Компанія           : " << left << setw(44) << companyName << "|\n";
        cout << "| ЄДРПОУ             : " << left << setw(44) << companyID << "|\n";
        cout << "| Контактна особа    : " << left << setw(44) << contactPerson << "|\n";
        cout << "| Номер договору     : " << left << setw(44) << contractNumber << "|\n";
        cout << "| Дата договору      : " << left << setw(44) << contractDate << "|\n";
        cout << "| Кредитний ліміт    : " << left << setw(44) << to_string(creditLimit) + " грн" << "|\n";
        cout << "+--------------------------------------------------------------------+\n";
    }

    void input() override {
        Client::input();
        cout << "  Назва компанії        : "; getline(cin, companyName);
        cout << "  ЄДРПОУ                : "; getline(cin, companyID);
        cout << "  Контактна особа       : "; getline(cin, contactPerson);
        cout << "  Номер договору        : "; getline(cin, contractNumber);
        cout << "  Дата договору         : "; getline(cin, contractDate);
        cout << "  Кредитний ліміт (грн) : "; cin >> creditLimit; cin.ignore();
    }

    string serialize() const override {
        ostringstream oss;
        oss << Client::serialize() << ";" << companyName << ";" << companyID << ";"
            << contactPerson << ";" << contractNumber << ";" << contractDate << ";" << creditLimit;
        return oss.str();
    }

    void deserialize(const string& line) override {
        istringstream iss(line);
        string token;
        getline(iss, token, ';');
        getline(iss, token, ';'); id = stoi(token);
        getline(iss, name, ';');
        getline(iss, phone, ';');
        getline(iss, email, ';');
        getline(iss, registrationDate, ';');
        getline(iss, companyName, ';');
        getline(iss, companyID, ';');
        getline(iss, contactPerson, ';');
        getline(iss, contractNumber, ';');
        getline(iss, contractDate, ';');
        getline(iss, token, ';'); creditLimit = stod(token);
    }
};


// ======================================================================
// 5. КЛАС ORDER (ЗАМОВЛЕННЯ)
// ======================================================================

class Order {
private:
    int orderId;
    string date;
    double amount;
    int clientId;
    string description;
    string status;

public:
    Order() : orderId(0), date(""), amount(0.0), clientId(0), description(""), status("Нове") {}
    Order(int orderId, const string& date, double amount, int clientId,
        const string& description = "", const string& status = "Нове")
        : orderId(orderId), date(date), amount(amount),
        clientId(clientId), description(description), status(status) {
    }

    int getOrderId() const { return orderId; }
    string getDate() const { return date; }
    double getAmount() const { return amount; }
    int getClientId() const { return clientId; }
    string getDescription() const { return description; }
    string getStatus() const { return status; }

    void setOrderId(int id) { if (id > 0) orderId = id; }
    void setDate(const string& d) { if (isValidDate(d)) date = d; }
    void setAmount(double a) { if (a >= 0) amount = a; }
    void setClientId(int id) { clientId = id; }
    void setDescription(const string& d) { description = d; }
    void setStatus(const string& s) { status = s; }

    void display() const {
        cout << "  +------------------------------------------------------------------+\n";
        cout << "  | ЗАМОВЛЕННЯ                                                       |\n";
        cout << "  +------------------------------------------------------------------+\n";
        cout << "  | Номер : " << left << setw(57) << orderId << "|\n";
        cout << "  | Дата  : " << left << setw(57) << date << "|\n";
        cout << "  | Сума  : " << left << setw(57) << to_string(amount) + " грн" << "|\n";
        cout << "  | Клієнт ID : " << left << setw(51) << clientId << "|\n";
        cout << "  | Статус    : " << left << setw(51) << status << "|\n";
        cout << "  | Опис      : " << left << setw(51) << description << "|\n";
        cout << "  +------------------------------------------------------------------+\n";
    }

    void displayWithClientName(const string& clientName) const {
        cout << "  +------------------------------------------------------------------+\n";
        cout << "  | ЗАМОВЛЕННЯ                                                       |\n";
        cout << "  +------------------------------------------------------------------+\n";
        cout << "  | Номер    : " << left << setw(54) << orderId << "|\n";
        cout << "  | Дата     : " << left << setw(54) << date << "|\n";
        cout << "  | Сума     : " << left << setw(54) << to_string(amount) + " грн" << "|\n";
        cout << "  | Клієнт   : " << left << setw(54) << clientName << "|\n";
        cout << "  | Статус   : " << left << setw(54) << status << "|\n";
        cout << "  | Опис     : " << left << setw(54) << description << "|\n";
        cout << "  +------------------------------------------------------------------+\n";
    }

    void input(int cid) {
        clientId = cid;
        cout << "  Дата (ДД.ММ.РРРР)           : "; getline(cin, date);
        if (!isValidDate(date)) date = getCurrentDate();
        cout << "  Сума (грн)                  : "; cin >> amount; cin.ignore();
        cout << "  Опис                        : "; getline(cin, description);
        cout << "  Статус (Нове/В обробці/Відправлено/Завершено): ";
        getline(cin, status);
        if (status.empty()) status = "Нове";
    }

    string serialize() const {
        ostringstream oss;
        oss << "ЗАМОВЛЕННЯ;" << orderId << ";" << date << ";" << amount
            << ";" << clientId << ";" << description << ";" << status;
        return oss.str();
    }

    void deserialize(const string& line) {
        istringstream iss(line);
        string token;
        getline(iss, token, ';');
        getline(iss, token, ';'); orderId = stoi(token);
        getline(iss, date, ';');
        getline(iss, token, ';'); amount = stod(token);
        getline(iss, token, ';'); clientId = stoi(token);
        getline(iss, description, ';');
        getline(iss, status);
    }
};


// ======================================================================
// 6. КЛАС PAYMENT (ПЛАТІЖ)
// ======================================================================

class Payment {
private:
    int paymentId;
    int orderId;
    double amount;
    string date;
    string method;
    bool isConfirmed;
    string transactionId;

public:
    Payment() : paymentId(0), orderId(0), amount(0.0), date(""),
        method(""), isConfirmed(false), transactionId("") {
    }
    Payment(int paymentId, int orderId, double amount,
        const string& date, const string& method, bool isConfirmed = false,
        const string& transactionId = "")
        : paymentId(paymentId), orderId(orderId), amount(amount),
        date(date), method(method), isConfirmed(isConfirmed), transactionId(transactionId) {
    }

    int getPaymentId() const { return paymentId; }
    int getOrderId() const { return orderId; }
    double getAmount() const { return amount; }
    string getDate() const { return date; }
    string getMethod() const { return method; }
    bool getIsConfirmed() const { return isConfirmed; }
    string getTransactionId() const { return transactionId; }

    void setPaymentId(int id) { if (id > 0) paymentId = id; }
    void setOrderId(int id) { orderId = id; }
    void setAmount(double a) { if (a >= 0) amount = a; }
    void setDate(const string& d) { if (isValidDate(d)) date = d; }
    void setMethod(const string& m) { method = m; }
    void setIsConfirmed(bool confirm) { isConfirmed = confirm; }
    void setTransactionId(const string& tid) { transactionId = tid; }

    void display() const {
        cout << "  +------------------------------------------------------------------+\n";
        cout << "  | ПЛАТІЖ                                                           |\n";
        cout << "  +------------------------------------------------------------------+\n";
        cout << "  | Номер платежу   : " << left << setw(47) << paymentId << "|\n";
        cout << "  | Номер замовлення: " << left << setw(47) << orderId << "|\n";
        cout << "  | Сума            : " << left << setw(47) << to_string(amount) + " грн" << "|\n";
        cout << "  | Дата            : " << left << setw(47) << date << "|\n";
        cout << "  | Метод           : " << left << setw(47) << method << "|\n";
        cout << "  | Підтверджено    : " << left << setw(47) << (isConfirmed ? "Так" : "Ні") << "|\n";
        cout << "  | Transaction ID  : " << left << setw(47) << transactionId << "|\n";
        cout << "  +------------------------------------------------------------------+\n";
    }

    void input(int oid) {
        orderId = oid;
        cout << "  Дата (ДД.ММ.РРРР)           : "; getline(cin, date);
        if (!isValidDate(date)) date = getCurrentDate();
        cout << "  Сума (грн)                  : "; cin >> amount; cin.ignore();
        cout << "  Метод (Готівка/Картка/Переказ): ";
        getline(cin, method);
        cout << "  Підтверджено (1-Так/0-Ні)   : ";
        int conf; cin >> conf; cin.ignore();
        isConfirmed = (conf == 1);
        cout << "  Transaction ID              : "; getline(cin, transactionId);
    }

    string serialize() const {
        ostringstream oss;
        oss << "ПЛАТІЖ;" << paymentId << ";" << orderId << ";" << amount
            << ";" << date << ";" << method << ";" << (isConfirmed ? "1" : "0")
            << ";" << transactionId;
        return oss.str();
    }

    void deserialize(const string& line) {
        istringstream iss(line);
        string token;
        getline(iss, token, ';');
        getline(iss, token, ';'); paymentId = stoi(token);
        getline(iss, token, ';'); orderId = stoi(token);
        getline(iss, token, ';'); amount = stod(token);
        getline(iss, date, ';');
        getline(iss, method, ';');
        getline(iss, token, ';'); isConfirmed = (token == "1");
        getline(iss, transactionId);
    }
};


// ======================================================================
// 7. КЛАС DATABASE (СХОВИЩЕ ДАНИХ)
// ======================================================================

class Database {
private:
    vector<unique_ptr<Client>> clients;
    vector<Order> orders;
    vector<Payment> payments;
    int nextClientId;
    int nextOrderId;
    int nextPaymentId;

    int findClientIndex(int id) const {
        for (size_t i = 0; i < clients.size(); ++i) {
            if (clients[i]->getId() == id) return static_cast<int>(i);
        }
        return -1;
    }

    int findOrderIndexById(int id) const {
        for (size_t i = 0; i < orders.size(); ++i) {
            if (orders[i].getOrderId() == id) return static_cast<int>(i);
        }
        return -1;
    }

    string getClientNameById(int id) const {
        int idx = findClientIndex(id);
        if (idx != -1) return clients[idx]->getName();
        return "Невідомий клієнт";
    }

public:
    Database() : nextClientId(1), nextOrderId(1), nextPaymentId(1) {
        initializeTestData();
    }

    void initializeTestData() {
        // Додаємо тестових клієнтів
        auto client1 = make_unique<Client>();
        client1->setId(1);
        client1->setName("Руслан Шевченко");
        client1->setPhone("0671234567");
        client1->setEmail("ruslan.shevchenko@gmail.com");
        client1->setRegistrationDate("15.01.2024");
        clients.push_back(move(client1));
        nextClientId = 2;

        auto client2 = make_unique<Client>();
        client2->setId(2);
        client2->setName("Марія Петренко");
        client2->setPhone("0982345678");
        client2->setEmail("maria.petrenko@ukr.net");
        client2->setRegistrationDate("20.02.2024");
        clients.push_back(move(client2));
        nextClientId = 3;

        auto vip1 = make_unique<VIPClient>();
        vip1->setId(3);
        vip1->setName("Андрій Коваленко");
        vip1->setPhone("0503456789");
        vip1->setEmail("andriy.kovalenko@gmail.com");
        vip1->setRegistrationDate("10.03.2024");
        vip1->setDiscount(15);
        vip1->setLevel("Gold");
        vip1->setBonusPoints(1250);
        vip1->setPersonalManager("Іванна Мельник");
        vip1->setBirthday("12.05.1985");
        clients.push_back(move(vip1));
        nextClientId = 4;

        auto vip2 = make_unique<VIPClient>();
        vip2->setId(4);
        vip2->setName("Оксана Лисенко");
        vip2->setPhone("0734567890");
        vip2->setEmail("oksana.lysenko@gmail.com");
        vip2->setRegistrationDate("05.04.2024");
        vip2->setDiscount(25);
        vip2->setLevel("Platinum");
        vip2->setBonusPoints(3450);
        vip2->setPersonalManager("Сергій Бондар");
        vip2->setBirthday("23.09.1990");
        clients.push_back(move(vip2));
        nextClientId = 5;

        auto corp1 = make_unique<CorporateClient>();
        corp1->setId(5);
        corp1->setName("Тетяна Мороз");
        corp1->setPhone("0675678901");
        corp1->setEmail("tetyana.moroz@company.com");
        corp1->setRegistrationDate("12.05.2024");
        corp1->setCompanyName("ТОВ Енергія Плюс");
        corp1->setCompanyID("34567890");
        corp1->setContactPerson("Ігор Соколов");
        corp1->setContractNumber("КД-2024-001");
        corp1->setContractDate("01.01.2024");
        corp1->setCreditLimit(50000);
        clients.push_back(move(corp1));
        nextClientId = 6;

        auto corp2 = make_unique<CorporateClient>();
        corp2->setId(6);
        corp2->setName("Микола Гончаренко");
        corp2->setPhone("0986789012");
        corp2->setEmail("mykola.goncharenko@bigcompany.ua");
        corp2->setRegistrationDate("18.06.2024");
        corp2->setCompanyName("ПП Гончаренко і Ко");
        corp2->setCompanyID("45678901");
        corp2->setContactPerson("Олена Гончаренко");
        corp2->setContractNumber("КД-2024-045");
        corp2->setContractDate("15.03.2024");
        corp2->setCreditLimit(75000);
        clients.push_back(move(corp2));
        nextClientId = 7;

        // Додаємо замовлення
        Order o1; o1.setOrderId(1); o1.setDate("15.01.2024"); o1.setAmount(1500); o1.setClientId(1); o1.setDescription("Ноутбук Lenovo"); o1.setStatus("Завершено"); orders.push_back(o1);
        Order o2; o2.setOrderId(2); o2.setDate("20.02.2024"); o2.setAmount(300); o2.setClientId(2); o2.setDescription("Канцтовари оптом"); o2.setStatus("Відправлено"); orders.push_back(o2);
        Order o3; o3.setOrderId(3); o3.setDate("10.03.2024"); o3.setAmount(4500); o3.setClientId(3); o3.setDescription("VIP-абонемент на рік"); o3.setStatus("Завершено"); orders.push_back(o3);
        Order o4; o4.setOrderId(4); o4.setDate("05.04.2024"); o4.setAmount(750); o4.setClientId(4); o4.setDescription("Парфуми"); o4.setStatus("В обробці"); orders.push_back(o4);
        Order o5; o5.setOrderId(5); o5.setDate("12.05.2024"); o5.setAmount(12500); o5.setClientId(5); o5.setDescription("Серверне обладнання"); o5.setStatus("Нове"); orders.push_back(o5);
        Order o6; o6.setOrderId(6); o6.setDate("18.06.2024"); o6.setAmount(2200); o6.setClientId(6); o6.setDescription("Планшет Samsung"); o6.setStatus("Відправлено"); orders.push_back(o6);
        Order o7; o7.setOrderId(7); o7.setDate("22.07.2024"); o7.setAmount(890); o7.setClientId(1); o7.setDescription("Монітор Dell"); o7.setStatus("Завершено"); orders.push_back(o7);
        Order o8; o8.setOrderId(8); o8.setDate("30.08.2024"); o8.setAmount(3400); o8.setClientId(3); o8.setDescription("Ігрова консоль"); o8.setStatus("В обробці"); orders.push_back(o8);
        Order o9; o9.setOrderId(9); o9.setDate("14.09.2024"); o9.setAmount(6700); o9.setClientId(5); o9.setDescription("Програмне забезпечення"); o9.setStatus("Нове"); orders.push_back(o9);
        Order o10; o10.setOrderId(10); o10.setDate("25.10.2024"); o10.setAmount(450); o10.setClientId(2); o10.setDescription("Клавіатура та миша"); o10.setStatus("Завершено"); orders.push_back(o10);
        Order o11; o11.setOrderId(11); o11.setDate("05.11.2024"); o11.setAmount(1850); o11.setClientId(4); o11.setDescription("Смарт-годинник"); o11.setStatus("Відправлено"); orders.push_back(o11);
        Order o12; o12.setOrderId(12); o12.setDate("10.12.2024"); o12.setAmount(9200); o12.setClientId(6); o12.setDescription("Ноутбук Apple MacBook"); o12.setStatus("В обробці"); orders.push_back(o12);
        nextOrderId = 13;

        // Додаємо платежі
        Payment p1; p1.setPaymentId(1); p1.setOrderId(1); p1.setAmount(1500); p1.setDate("15.01.2024"); p1.setMethod("Картка"); p1.setIsConfirmed(true); p1.setTransactionId("TXN123456"); payments.push_back(p1);
        Payment p2; p2.setPaymentId(2); p2.setOrderId(2); p2.setAmount(300); p2.setDate("20.02.2024"); p2.setMethod("Готівка"); p2.setIsConfirmed(true); p2.setTransactionId("CASH001"); payments.push_back(p2);
        Payment p3; p3.setPaymentId(3); p3.setOrderId(3); p3.setAmount(4500); p3.setDate("10.03.2024"); p3.setMethod("Переказ"); p3.setIsConfirmed(true); p3.setTransactionId("TRF789012"); payments.push_back(p3);
        Payment p4; p4.setPaymentId(4); p4.setOrderId(4); p4.setAmount(750); p4.setDate("10.04.2024"); p4.setMethod("Картка"); p4.setIsConfirmed(true); p4.setTransactionId("TXN789012"); payments.push_back(p4);
        Payment p5; p5.setPaymentId(5); p5.setOrderId(5); p5.setAmount(5000); p5.setDate("15.05.2024"); p5.setMethod("Переказ"); p5.setIsConfirmed(false); p5.setTransactionId("TRF345678"); payments.push_back(p5);
        Payment p6; p6.setPaymentId(6); p6.setOrderId(7); p6.setAmount(890); p6.setDate("25.07.2024"); p6.setMethod("Готівка"); p6.setIsConfirmed(true); p6.setTransactionId("CASH002"); payments.push_back(p6);
        Payment p7; p7.setPaymentId(7); p7.setOrderId(10); p7.setAmount(450); p7.setDate("28.10.2024"); p7.setMethod("Картка"); p7.setIsConfirmed(true); p7.setTransactionId("TXN901234"); payments.push_back(p7);
        Payment p8; p8.setPaymentId(8); p8.setOrderId(6); p8.setAmount(2200); p8.setDate("20.06.2024"); p8.setMethod("Картка"); p8.setIsConfirmed(true); p8.setTransactionId("TXN567890"); payments.push_back(p8);
        nextPaymentId = 9;
    }

    // ==================== РОБОТА З КЛІЄНТАМИ ====================

    void addClient() {
        cout << "\n========================================\n";
        cout << "           ДОДАТИ КЛІЄНТА\n";
        cout << "========================================\n";
        cout << "  Тип клієнта:\n";
        cout << "  1 - Звичайний\n";
        cout << "  2 - VIP\n";
        cout << "  3 - Корпоративний\n";
        cout << "  Вибір: ";

        int choice;
        cin >> choice; clearInput();

        unique_ptr<Client> newClient;

        switch (choice) {
        case 1: newClient = make_unique<Client>(); break;
        case 2: newClient = make_unique<VIPClient>(); break;
        case 3: newClient = make_unique<CorporateClient>(); break;
        default:
            cout << "  [Помилка] Невідомий тип клієнта.\n";
            return;
        }

        newClient->setId(nextClientId);
        newClient->input();

        cout << "\n  [ГОТОВО] Клієнта додано з ID = " << nextClientId << "\n";
        nextClientId++;
        clients.push_back(move(newClient));
    }

    void displayAll() const {
        if (clients.empty()) {
            cout << "  База клієнтів порожня.\n";
            return;
        }
        cout << "\n==================== ВСІ КЛІЄНТИ (" << clients.size() << ") ====================\n";
        for (const auto& c : clients) {
            c->display();
        }
    }

    void findClient() const {
        cout << "\n========================================\n";
        cout << "           ПОШУК КЛІЄНТА\n";
        cout << "========================================\n";
        cout << "  Пошук за:\n";
        cout << "  1 - ID\n";
        cout << "  2 - Ім'ям (регістронезалежно)\n";
        cout << "  Вибір: ";
        int opt; cin >> opt; clearInput();

        if (opt == 1) {
            cout << "  Введіть ID: ";
            int id; cin >> id; clearInput();
            int idx = findClientIndex(id);
            if (idx == -1) {
                cout << "  [Результат] Клієнта з ID " << id << " не знайдено.\n";
                return;
            }
            cout << "\n  [Результат] Знайдено клієнта:\n";
            clients[idx]->display();
        }
        else if (opt == 2) {
            cout << "  Введіть ім'я (або частину імені): ";
            string query; getline(cin, query);

            if (query.empty()) {
                cout << "  [Помилка] Запит не може бути порожнім.\n";
                return;
            }

            cout << "\n  [Результат] Пошук за запитом: \"" << query << "\"\n";
            cout << "  (регістр символів не враховується)\n";

            vector<int> foundIndices;
            for (size_t i = 0; i < clients.size(); ++i) {
                if (containsIgnoreCase(clients[i]->getName(), query)) {
                    foundIndices.push_back(static_cast<int>(i));
                }
            }

            if (foundIndices.empty()) {
                cout << "\n  [Результат] Клієнтів з ім'ям, що містить \"" << query << "\", не знайдено.\n";
                return;
            }

            cout << "\n  [Результат] Знайдено " << foundIndices.size() << " клієнт(ів):\n";
            for (int idx : foundIndices) {
                clients[idx]->display();
            }
        }
        else {
            cout << "  [Помилка] Невірний вибір.\n";
        }
    }

    void removeClient() {
        cout << "\n  ID клієнта для видалення: ";
        int id; cin >> id; clearInput();
        int idx = findClientIndex(id);
        if (idx == -1) { cout << "  Клієнта не знайдено.\n"; return; }

        auto itOrders = remove_if(orders.begin(), orders.end(),
            [id](const Order& o) { return o.getClientId() == id; });
        orders.erase(itOrders, orders.end());

        auto itPayments = remove_if(payments.begin(), payments.end(),
            [this, id](const Payment& p) {
                for (const auto& o : orders) {
                    if (o.getOrderId() == p.getOrderId() && o.getClientId() == id) return true;
                }
                return false;
            });
        payments.erase(itPayments, payments.end());

        clients.erase(clients.begin() + idx);
        cout << "  [ГОТОВО] Клієнта з ID " << id << " видалено разом з усіма його замовленнями та платежами.\n";
    }

    void editClient() {
        cout << "\n  ID клієнта для редагування: ";
        int id; cin >> id; clearInput();
        int idx = findClientIndex(id);
        if (idx == -1) { cout << "  Клієнта не знайдено.\n"; return; }

        cout << "  Поточні дані:\n";
        clients[idx]->display();

        cout << "\n  Введіть нові дані (або Enter для збереження поточних):\n";

        string tmp;
        cout << "  Нове ім'я [" << clients[idx]->getName() << "]: ";
        getline(cin, tmp);
        if (!tmp.empty()) clients[idx]->setName(tmp);

        cout << "  Новий телефон [" << clients[idx]->getPhone() << "]: ";
        getline(cin, tmp);
        if (!tmp.empty()) clients[idx]->setPhone(tmp);

        cout << "  Новий Email [" << clients[idx]->getEmail() << "]: ";
        getline(cin, tmp);
        if (!tmp.empty()) clients[idx]->setEmail(tmp);

        cout << "  [ГОТОВО] Дані клієнта оновлено.\n";
    }

    // ==================== РОБОТА З ЗАМОВЛЕННЯМИ ====================

    void addOrder() {
        if (clients.empty()) { cout << "  Немає клієнтів. Спочатку додайте клієнта.\n"; return; }

        cout << "\n  Виберіть клієнта для замовлення:\n";
        for (const auto& c : clients) {
            cout << "    ID " << c->getId() << " - " << c->getName() << "\n";
        }
        cout << "  ID клієнта: ";
        int cid; cin >> cid; clearInput();
        int idx = findClientIndex(cid);
        if (idx == -1) { cout << "  Клієнта не знайдено.\n"; return; }

        cout << "  Клієнт: " << clients[idx]->getName() << "\n";

        Order o;
        o.setOrderId(nextOrderId++);
        o.input(cid);
        orders.push_back(o);
        cout << "  [ГОТОВО] Замовлення додано (ID: " << o.getOrderId() << ").\n";
    }

    void displayOrders() const {
        if (orders.empty()) { cout << "  Немає замовлень.\n"; return; }
        cout << "\n==================== ВСІ ЗАМОВЛЕННЯ (" << orders.size() << ") ====================\n";
        for (const auto& o : orders) {
            string clientName = getClientNameById(o.getClientId());
            o.displayWithClientName(clientName);
        }
    }

    void displayOrdersForClient(int clientId) const {
        bool found = false;
        string clientName = getClientNameById(clientId);
        for (const auto& o : orders) {
            if (o.getClientId() == clientId) {
                o.displayWithClientName(clientName);
                found = true;
            }
        }
        if (!found) cout << "  Замовлень для цього клієнта не знайдено.\n";
    }

    void updateOrderStatus() {
        cout << "\n  ID замовлення: ";
        int id; cin >> id; clearInput();
        int idx = findOrderIndexById(id);
        if (idx == -1) { cout << "  Замовлення не знайдено.\n"; return; }

        orders[idx].display();
        cout << "\n  Новий статус (Нове/В обробці/Відправлено/Завершено): ";
        string status; getline(cin, status);
        orders[idx].setStatus(status);
        cout << "  [ГОТОВО] Статус оновлено.\n";
    }

    void filterOrdersByAmountRange() {
        cout << "\n  Мінімальна сума: ";
        double minA; cin >> minA;
        cout << "  Максимальна сума: ";
        double maxA; cin >> maxA; clearInput();

        bool found = false;
        for (const auto& o : orders) {
            if (o.getAmount() >= minA && o.getAmount() <= maxA) {
                string clientName = getClientNameById(o.getClientId());
                o.displayWithClientName(clientName);
                found = true;
            }
        }
        if (!found) cout << "  Замовлень у цьому діапазоні не знайдено.\n";
    }

    void sortOrdersByDate() {
        sort(orders.begin(), orders.end(),
            [](const Order& a, const Order& b) { return a.getDate() < b.getDate(); });
        cout << "\n  Замовлення відсортовано за датою.\n";
        displayOrders();
    }

    // ==================== РОБОТА З ПЛАТЕЖАМИ ====================

    void addPayment() {
        if (orders.empty()) { cout << "  Немає замовлень. Спочатку додайте замовлення.\n"; return; }

        cout << "\n  Виберіть замовлення для оплати:\n";
        for (const auto& o : orders) {
            cout << "    ID " << o.getOrderId() << " - Сума: " << o.getAmount() << " грн, Клієнт: " << getClientNameById(o.getClientId()) << "\n";
        }
        cout << "  ID замовлення: ";
        int oid; cin >> oid; clearInput();
        if (findOrderIndexById(oid) == -1) { cout << "  Замовлення не знайдено.\n"; return; }

        Payment p;
        p.setPaymentId(nextPaymentId++);
        p.input(oid);
        payments.push_back(p);
        cout << "  [ГОТОВО] Платіж додано (ID: " << p.getPaymentId() << ").\n";
    }

    void displayPayments() const {
        if (payments.empty()) { cout << "  Немає платежів.\n"; return; }
        cout << "\n==================== ВСІ ПЛАТЕЖІ (" << payments.size() << ") ====================\n";
        for (const auto& p : payments) p.display();
    }

    // ==================== СТАТИСТИКА ТА ЗВІТИ ====================

    void showStatistics() const {
        cout << "\n========================================\n";
        cout << "           СТАТИСТИКА СИСТЕМИ\n";
        cout << "========================================\n";

        cout << "\n  ---------- КЛІЄНТИ ----------\n";
        cout << "    Всього клієнтів      : " << clients.size() << "\n";

        int vipCount = 0, corpCount = 0, regularCount = 0;
        for (const auto& c : clients) {
            if (c->getType() == "VIP") vipCount++;
            else if (c->getType() == "КОРПОРАТИВНИЙ") corpCount++;
            else regularCount++;
        }
        cout << "    Звичайні клієнти    : " << regularCount << "\n";
        cout << "    VIP клієнти         : " << vipCount << "\n";
        cout << "    Корпоративні        : " << corpCount << "\n";

        cout << "\n  ---------- ЗАМОВЛЕННЯ ----------\n";
        cout << "    Всього замовлень    : " << orders.size() << "\n";

        double totalAmount = 0;
        for (const auto& o : orders) totalAmount += o.getAmount();
        cout << "    Загальна сума       : " << totalAmount << " грн\n";

        if (!orders.empty()) {
            cout << "    Середня сума        : " << (totalAmount / orders.size()) << " грн\n";
            cout << "    Найбільша сума     : " << (*max_element(orders.begin(), orders.end(),
                [](const Order& a, const Order& b) { return a.getAmount() < b.getAmount(); })).getAmount() << " грн\n";
            cout << "    Найменша сума      : " << (*min_element(orders.begin(), orders.end(),
                [](const Order& a, const Order& b) { return a.getAmount() < b.getAmount(); })).getAmount() << " грн\n";
        }

        cout << "\n  ---------- ПЛАТЕЖІ ----------\n";
        cout << "    Всього платежів     : " << payments.size() << "\n";

        double totalPaid = 0;
        for (const auto& p : payments) if (p.getIsConfirmed()) totalPaid += p.getAmount();
        cout << "    Сплачено всього     : " << totalPaid << " грн\n";
        cout << "    Заборгованість      : " << (totalAmount - totalPaid) << " грн\n";

        if (totalAmount > 0) {
            cout << "    Відсоток оплати     : " << (totalPaid / totalAmount * 100) << "%\n";
        }

        cout << "========================================\n";
    }

    void filterClientsByDateRange() {
        cout << "\n  Введіть початкову дату (ДД.ММ.РРРР): ";
        string startDate; getline(cin, startDate);
        cout << "  Введіть кінцеву дату (ДД.ММ.РРРР): ";
        string endDate; getline(cin, endDate);

        bool found = false;
        for (const auto& c : clients) {
            if (c->getRegistrationDate() >= startDate && c->getRegistrationDate() <= endDate) {
                c->display();
                found = true;
            }
        }
        if (!found) cout << "  Клієнтів за цей період не знайдено.\n";
    }

    void getTopSpender() {
        if (clients.empty()) { cout << "  Немає клієнтів.\n"; return; }

        int topClientId = -1;
        double maxAmount = -1;

        for (const auto& c : clients) {
            double total = 0;
            for (const auto& o : orders) {
                if (o.getClientId() == c->getId()) total += o.getAmount();
            }
            if (total > maxAmount) {
                maxAmount = total;
                topClientId = c->getId();
            }
        }

        if (topClientId != -1 && maxAmount > 0) {
            int idx = findClientIndex(topClientId);
            cout << "\n  ========== КЛІЄНТ З НАЙБІЛЬШОЮ СУМОЮ ЗАМОВЛЕНЬ ==========\n";
            clients[idx]->display();
            cout << "\n  Загальна сума замовлень: " << maxAmount << " грн\n";
            cout << "  ===========================================================\n";
        }
        else {
            cout << "  Немає замовлень для аналізу.\n";
        }
    }

    void sortClientsByName() {
        vector<unique_ptr<Client>> sorted = move(clients);
        sort(sorted.begin(), sorted.end(),
            [](const unique_ptr<Client>& a, const unique_ptr<Client>& b) {
                return toLower(a->getName()) < toLower(b->getName());
            });
        cout << "\n  Клієнтів відсортовано за ім'ям (алфавітно, регістронезалежно).\n";
        for (const auto& c : sorted) c->display();
        clients = move(sorted);
    }

    void exportReportToCSV() {
        string filename = "zvit_" + getCurrentDate() + ".csv";
        ofstream file(filename);
        if (!file.is_open()) {
            cout << "  [Помилка] Не вдалося створити звіт.\n";
            return;
        }

        file << "Тип;ID;ПІБ;Телефон;Email;Дата реєстрації;Сума замовлень;Кількість замовлень;Додатково\n";
        for (const auto& c : clients) {
            double total = 0;
            int orderCount = 0;
            for (const auto& o : orders) {
                if (o.getClientId() == c->getId()) {
                    total += o.getAmount();
                    orderCount++;
                }
            }
            file << c->getType() << ";" << c->getId() << ";" << c->getName() << ";"
                << c->getPhone() << ";" << c->getEmail() << ";" << c->getRegistrationDate()
                << ";" << total << ";" << orderCount << ";";

            if (c->getType() == "VIP") {
                auto* vip = dynamic_cast<VIPClient*>(c.get());
                if (vip) {
                    file << "Знижка:" << vip->getDiscount() << "%;Рівень:" << vip->getLevel()
                        << ";Бонуси:" << vip->getBonusPoints() << ";Менеджер:" << vip->getPersonalManager();
                }
            }
            else if (c->getType() == "КОРПОРАТИВНИЙ") {
                auto* corp = dynamic_cast<CorporateClient*>(c.get());
                if (corp) {
                    file << "Компанія:" << corp->getCompanyName() << ";ЄДРПОУ:" << corp->getCompanyID()
                        << ";Кредит:" << corp->getCreditLimit() << "грн";
                }
            }
            file << "\n";
        }

        file << "\n\n=== ЗАМОВЛЕННЯ ===\n";
        file << "ID замовлення;Дата;Сума;ID клієнта;Статус;Опис\n";
        for (const auto& o : orders) {
            file << o.getOrderId() << ";" << o.getDate() << ";" << o.getAmount()
                << ";" << o.getClientId() << ";" << o.getStatus() << ";" << o.getDescription() << "\n";
        }

        file << "\n\n=== ПЛАТЕЖІ ===\n";
        file << "ID платежу;ID замовлення;Сума;Дата;Метод;Підтверджено;Transaction ID\n";
        for (const auto& p : payments) {
            file << p.getPaymentId() << ";" << p.getOrderId() << ";" << p.getAmount()
                << ";" << p.getDate() << ";" << p.getMethod() << ";" << (p.getIsConfirmed() ? "Так" : "Ні")
                << ";" << p.getTransactionId() << "\n";
        }

        file.close();
        cout << "  [ГОТОВО] Звіт експортовано у файл: " << filename << "\n";
        cout << "  Файл збережено в папці з програмою.\n";
    }

    // ==================== РОБОТА З ФАЙЛАМИ ====================

    void saveToFile(const string& filename) const {
        ofstream file(filename, ios::out);
        if (!file.is_open()) {
            cerr << "[Помилка] Не вдалося відкрити файл для запису: " << filename << "\n";
            return;
        }

        // Записуємо заголовок файлу
        file << "# Файл даних CRM-системи\n";
        file << "# Формат: ТИП;ID;Ім'я;Телефон;Email;Дата;Додаткові_поля\n";
        file << "# Створено: " << getCurrentDate() << "\n\n";

        // Записуємо клієнтів
        for (const auto& c : clients) file << c->serialize() << "\n";

        file << "\n# ========== ЗАМОВЛЕННЯ ==========\n\n";
        for (const auto& o : orders) file << o.serialize() << "\n";

        file << "\n# ========== ПЛАТЕЖІ ==========\n\n";
        for (const auto& p : payments) file << p.serialize() << "\n";

        file.close();
        cout << "  [ГОТОВО] Дані збережено у файл: " << filename << "\n";
        cout << "  Збережено " << clients.size() << " клієнтів, "
            << orders.size() << " замовлень, "
            << payments.size() << " платежів.\n";
    }

    void loadFromFile(const string& filename) {
        ifstream file(filename);
        if (!file.is_open()) {
            cerr << "[Помилка] Не вдалося відкрити файл: " << filename << "\n";
            cout << "  Створюємо нову порожню базу даних.\n";
            return;
        }

        clients.clear();
        orders.clear();
        payments.clear();
        nextClientId = 1;
        nextOrderId = 1;
        nextPaymentId = 1;

        string line;
        while (getline(file, line)) {
            if (line.empty() || line[0] == '#') continue;

            string type = line.substr(0, line.find(';'));

            if (type == "КЛІЄНТ") {
                auto c = make_unique<Client>();
                c->deserialize(line);
                if (c->getId() >= nextClientId) nextClientId = c->getId() + 1;
                clients.push_back(move(c));
            }
            else if (type == "VIP") {
                auto c = make_unique<VIPClient>();
                c->deserialize(line);
                if (c->getId() >= nextClientId) nextClientId = c->getId() + 1;
                clients.push_back(move(c));
            }
            else if (type == "КОРПОРАТИВНИЙ") {
                auto c = make_unique<CorporateClient>();
                c->deserialize(line);
                if (c->getId() >= nextClientId) nextClientId = c->getId() + 1;
                clients.push_back(move(c));
            }
            else if (type == "ЗАМОВЛЕННЯ") {
                Order o;
                o.deserialize(line);
                if (o.getOrderId() >= nextOrderId) nextOrderId = o.getOrderId() + 1;
                orders.push_back(o);
            }
            else if (type == "ПЛАТІЖ") {
                Payment p;
                p.deserialize(line);
                if (p.getPaymentId() >= nextPaymentId) nextPaymentId = p.getPaymentId() + 1;
                payments.push_back(p);
            }
        }

        file.close();
        cout << "  [ГОТОВО] Завантажено " << clients.size() << " клієнтів, "
            << orders.size() << " замовлень, "
            << payments.size() << " платежів.\n";
    }
};


// ======================================================================
// 8. ФУНКЦІЇ МЕНЮ
// ======================================================================

void showMainMenu() {
    cout << "\n=============================================================================\n";
    cout << "                             ГОЛОВНЕ МЕНЮ\n";
    cout << "=============================================================================\n";
    cout << "  1 - Додати клієнта\n";
    cout << "  2 - Показати всіх клієнтів\n";
    cout << "  3 - Знайти клієнта (за ID або ім'ям)\n";
    cout << "  4 - Видалити клієнта\n";
    cout << "  5 - Редагувати клієнта\n";
    cout << "  6 - Меню замовлень\n";
    cout << "  7 - Меню платежів\n";
    cout << "  8 - Меню звітів\n";
    cout << "  9 - Зберегти дані у файл\n";
    cout << " 10 - Завантажити дані з файлу\n";
    cout << "  0 - Вихід\n";
    cout << "=============================================================================\n";
    cout << "  Ваш вибір: ";
}

void showOrdersMenu() {
    cout << "\n=============================================================================\n";
    cout << "                             МЕНЮ ЗАМОВЛЕНЬ\n";
    cout << "=============================================================================\n";
    cout << "  1 - Додати замовлення\n";
    cout << "  2 - Показати всі замовлення\n";
    cout << "  3 - Замовлення клієнта\n";
    cout << "  4 - Оновити статус замовлення\n";
    cout << "  5 - Фільтр за сумою\n";
    cout << "  6 - Сортувати за датою\n";
    cout << "  0 - Назад\n";
    cout << "=============================================================================\n";
    cout << "  Ваш вибір: ";
}

void showPaymentsMenu() {
    cout << "\n=============================================================================\n";
    cout << "                             МЕНЮ ПЛАТЕЖІВ\n";
    cout << "=============================================================================\n";
    cout << "  1 - Додати платіж\n";
    cout << "  2 - Показати всі платежі\n";
    cout << "  0 - Назад\n";
    cout << "=============================================================================\n";
    cout << "  Ваш вибір: ";
}

void showReportsMenu() {
    cout << "\n=============================================================================\n";
    cout << "                             МЕНЮ ЗВІТІВ\n";
    cout << "=============================================================================\n";
    cout << "  1 - Статистика системи\n";
    cout << "  2 - Фільтр клієнтів за датою\n";
    cout << "  3 - Найбільший покупець\n";
    cout << "  4 - Сортувати клієнтів за ім'ям\n";
    cout << "  5 - Експортувати звіт у CSV\n";
    cout << "  0 - Назад\n";
    cout << "=============================================================================\n";
    cout << "  Ваш вибір: ";
}

void ordersMenu(Database& db) {
    int choice = -1;
    while (choice != 0) {
        showOrdersMenu();
        if (!(cin >> choice)) { clearInput(); cout << "  Некоректне введення.\n"; continue; }
        clearInput();

        switch (choice) {
        case 1: db.addOrder(); break;
        case 2: db.displayOrders(); break;
        case 3: {
            cout << "  ID клієнта: ";
            int cid; cin >> cid; clearInput();
            db.displayOrdersForClient(cid);
            break;
        }
        case 4: db.updateOrderStatus(); break;
        case 5: db.filterOrdersByAmountRange(); break;
        case 6: db.sortOrdersByDate(); break;
        case 0: break;
        default: cout << "  Невідома команда.\n";
        }
    }
}

void paymentsMenu(Database& db) {
    int choice = -1;
    while (choice != 0) {
        showPaymentsMenu();
        if (!(cin >> choice)) { clearInput(); cout << "  Некоректне введення.\n"; continue; }
        clearInput();

        switch (choice) {
        case 1: db.addPayment(); break;
        case 2: db.displayPayments(); break;
        case 0: break;
        default: cout << "  Невідома команда.\n";
        }
    }
}

void reportsMenu(Database& db) {
    int choice = -1;
    while (choice != 0) {
        showReportsMenu();
        if (!(cin >> choice)) { clearInput(); cout << "  Некоректне введення.\n"; continue; }
        clearInput();

        switch (choice) {
        case 1: db.showStatistics(); break;
        case 2: db.filterClientsByDateRange(); break;
        case 3: db.getTopSpender(); break;
        case 4: db.sortClientsByName(); break;
        case 5: db.exportReportToCSV(); break;
        case 0: break;
        default: cout << "  Невідома команда.\n";
        }
    }
}


// ======================================================================
// 9. ГОЛОВНА ФУНКЦІЯ MAIN
// ======================================================================

int main() {
    SetConsoleOutputCP(1251);
    SetConsoleCP(1251);

    Database db;
    const string FILE_NAME = "clients.csv";

    cout << "\n";
    cout << "=============================================================================\n";
    cout << "                    CRM-СИСТЕМА ДЛЯ ОБЛІКУ КЛІЄНТСЬКОЇ БАЗИ\n";
    cout << "=============================================================================\n";
    cout << "      Розробник: Токарєв С.О.\n";
    cout << "      Група: ІП-22-1\n";
    cout << "      Рік: 2024\n";
    cout << "=============================================================================\n";
    cout << "\n  Завантаження даних з файлу...\n";

    db.loadFromFile(FILE_NAME);

    int choice = -1;
    while (choice != 0) {
        showMainMenu();

        if (!(cin >> choice)) {
            cout << "  Некоректне введення. Введіть число.\n";
            clearInput();
            continue;
        }
        clearInput();

        switch (choice) {
        case 1: db.addClient(); break;
        case 2: db.displayAll(); break;
        case 3: db.findClient(); break;
        case 4: db.removeClient(); break;
        case 5: db.editClient(); break;
        case 6: ordersMenu(db); break;
        case 7: paymentsMenu(db); break;
        case 8: reportsMenu(db); break;
        case 9: db.saveToFile(FILE_NAME); break;
        case 10: db.loadFromFile(FILE_NAME); break;
        case 0:
            cout << "\n  Зберігаємо дані перед виходом...\n";
            db.saveToFile(FILE_NAME);
            cout << "\n  Дякуємо за використання CRM-системи!\n";
            cout << "  До побачення!\n\n";
            break;
        default:
            cout << "  Невідома команда. Спробуйте ще раз.\n";
        }
    }

    return 0;
}