#define NOMINMAX

#include <iostream>
#include <memory>
#include <limits>
#include <windows.h> 
#include <sstream> 
#include <cctype>  

#include "Customer.h"
#include "Admin.h"
#include "DataManager.h"
#include "Constants.h"

using namespace std;
using namespace UtilitiesPaymentSystem;

void PrintWelcomeMessage();
unique_ptr<User> PerformRegistration(DataManager& dataManager);

bool IsValidFullName(const string& name);
bool IsValidPassword(const string& pass);

void TrimRight(string& s) {
    while (!s.empty() && isspace(static_cast<unsigned char>(s.back()))) {
        s.pop_back();
    }
}

int main()
{
    SetConsoleOutputCP(1251);
    SetConsoleCP(1251);

    DataManager dataManager;
    PrintWelcomeMessage();

    string inputName;
    string inputPassword;
    unique_ptr<User> currentUser = nullptr;
    int choice = 0;

    while (!currentUser && choice != 3)
    {
        cout << "\n------------------------------------------------------------" << endl;
        cout << "                       ГОЛОВНЕ МЕНЮ                         " << endl;
        cout << "------------------------------------------------------------" << endl;

        cout << "1. Увійти" << endl;
        cout << "2. Зареєструватися" << endl;
        cout << "3. Вихід" << endl;
        cout << "------------------------------------------------------------" << endl;
        cout << "Ваш вибір: ";

        if (!(cin >> choice)) {
            cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n');
            choice = 0; continue;
        }

        if (choice == 3) break;

        if (choice == 2)
        {
            currentUser = PerformRegistration(dataManager);
        }
        else if (choice == 1)
        {
            cout << "\nВведіть ПІБ / Логін: ";
            getline(cin >> ws, inputName);
            TrimRight(inputName);

            cout << "Введіть пароль: ";
            getline(cin >> ws, inputPassword);
            TrimRight(inputPassword);

            if (inputName == Constants::ADMIN_LOGIN_NAME) {
                if (inputPassword == Constants::ADMIN_PASSWORD)
                    currentUser = make_unique<Admin>(inputName, inputPassword, dataManager);
            }
            else {
                CustomerData* cd = dataManager.FindCustomer(inputName);
                if (cd && cd->password == inputPassword)
                    currentUser = make_unique<Customer>(inputName, inputPassword, dataManager, cd->fullName);
            }
            if (!currentUser) cout << "[ПОМИЛКА] Невірні дані." << endl;
        }
    }

    if (currentUser)
    {
        currentUser->ShowMenu();
    }

    dataManager.SaveData();
    return 0;
}

void PrintWelcomeMessage()
{
    cout << "============================================================" << endl;
    cout << "            СИСТЕМА ОПЛАТИ КОМУНАЛЬНИХ ПЛАТЕЖІВ             " << endl;
    cout << "============================================================" << endl;
}

bool IsValidFullName(const string& name)
{
    stringstream ss(name);
    string word;
    int count = 0;
    while (ss >> word) count++;
    return count == 3;
}

bool IsValidPassword(const string& pass)
{
    if (pass.length() < 6) return false;
    bool hasEnglishLetter = false;
    for (char c : pass) {
        if ((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z')) {
            hasEnglishLetter = true;
            break;
        }
    }
    return hasEnglishLetter;
}

unique_ptr<User> PerformRegistration(DataManager& dataManager)
{
    CustomerData newCustomer;
    string inputPassword;

    cout << "\n------------------------------------------------------------" << endl;
    cout << "                        РЕЄСТРАЦІЯ                          " << endl;
    cout << "                  (Введіть '0' для скасування)              " << endl;
    cout << "------------------------------------------------------------" << endl;

    while (true)
    {
        cout << "Введіть ПІБ (Прізвище Ім'я По-батькові): ";
        getline(cin >> ws, newCustomer.fullName);
        TrimRight(newCustomer.fullName);

        // *** ПЕРЕВІРКА НА ВИХІД ***
        if (newCustomer.fullName == "0" || newCustomer.fullName == "exit") {
            cout << "Реєстрацію скасовано." << endl;
            return nullptr;
        }

        if (!IsValidFullName(newCustomer.fullName)) {
            cout << "[ПОМИЛКА] ПІБ має складатися рівно з 3-х слів!" << endl;
            continue;
        }
        if (dataManager.FindCustomer(newCustomer.fullName) != nullptr) {
            cout << "[ПОМИЛКА] Користувач вже існує." << endl;
            return nullptr;
        }
        break;
    }

    cout << "Адреса: ";
    getline(cin >> ws, newCustomer.address);
    TrimRight(newCustomer.address);

    // *** ПЕРЕВІРКА НА ВИХІД ***
    if (newCustomer.address == "0" || newCustomer.address == "exit") {
        cout << "Реєстрацію скасовано." << endl;
        return nullptr;
    }

    while (true)
    {
        cout << "Створіть пароль (мін. 6 символів, хоча б 1 англ. літера): ";
        getline(cin >> ws, inputPassword);
        TrimRight(inputPassword);

        // *** ПЕРЕВІРКА НА ВИХІД ***
        if (inputPassword == "0" || inputPassword == "exit") {
            cout << "Реєстрацію скасовано." << endl;
            return nullptr;
        }

        if (!IsValidPassword(inputPassword)) {
            cout << "[ПОМИЛКА] Пароль має містити мін. 6 символів і одну англійську літеру." << endl;
            continue;
        }
        break;
    }
    newCustomer.password = inputPassword;

    for (int i = 0; i < static_cast<int>(ServiceType::TotalServices); ++i)
        newCustomer.serviceDebts[static_cast<ServiceType>(i)] = ServiceInfo{};

    if (dataManager.AddCustomer(newCustomer))
    {
        cout << "[УСПІХ] Реєстрація успішна! Вхід..." << endl;
        dataManager.SaveData();
        return make_unique<Customer>(newCustomer.fullName, newCustomer.password, dataManager, newCustomer.fullName);
    }

    return nullptr;
}