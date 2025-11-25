#include "Admin.h"
#include <iostream>
#include <limits>
#include <iomanip>

using namespace std;

namespace UtilitiesPaymentSystem
{
    Admin::Admin(const string& name, const string& password, DataManager& manager)
        : User(name, password), dataManager(manager)
    {
    }

    void Admin::ShowMenu() const
    {
        int choice;
        do
        {
            cout << "\n------------------------------------------------------------" << endl;
            cout << "                        АДМІН-ПАНЕЛЬ                        " << endl;
            cout << "------------------------------------------------------------" << endl;

            cout << "1. Створити обліковий запис" << endl;
            cout << "2. Видалити обліковий запис" << endl;
            cout << "3. Керування фінансами (Борг/Баланс)" << endl;
            cout << "4. Переглянути всі облікові записи" << endl;
            cout << "5. Історія клієнта" << endl;
            cout << "6. Вихід" << endl;
            cout << "------------------------------------------------------------" << endl;
            cout << "Ваш вибір: ";

            cin >> choice;
            if (cin.fail()) { cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n'); choice = 0; }

            switch (choice)
            {
            case 1: CreateAccount(); break;
            case 2: DeleteAccount(); break;
            case 3: UpdateDebt(); break;
            case 4: ViewAllAccounts(); break;
            case 5: {
                string name; cout << "Введіть ПІБ: "; cin.ignore(); getline(cin, name);
                CustomerData* c = dataManager.FindCustomer(name);
                if (c) {
                    cout << "\n---------------- ІСТОРІЯ: " << c->fullName << " ----------------" << endl;
                    // *** ОНОВЛЕНИЙ ВИВІД ***
                    cout << left << setw(18) << "ДАТА" << setw(50) << "ОПИС" << setw(15) << "СУМА" << "ЗАЛИШОК" << endl;
                    cout << "--------------------------------------------------------------------------------------------" << endl;

                    for (const auto& t : c->history) {
                        string amountStr;
                        if (t.description.find("Коригування") != string::npos) amountStr = to_string((int)t.amount);
                        else amountStr = (t.amount > 0 ? "+" : "") + to_string((int)t.amount);

                        cout << left << setw(18) << t.date
                            << setw(50) << t.description
                            << setw(15) << (amountStr + " грн")
                            << "бал: " << (int)t.balanceAfter << " грн" << endl;
                    }
                    cout << "--------------------------------------------------------------------------------------------" << endl;
                }
                else cout << "Не знайдено." << endl;
                break;
            }
            case 6: cout << "Вихід." << endl; break;
            default: cout << "Некоректно." << endl; break;
            }
        } while (choice != 6);
    }

    void Admin::CreateAccount() const {
        CustomerData newCustomer; string inputPassword;
        cout << "\n--- СТВОРЕННЯ ---" << endl;
        cout << "ПІБ: "; cin.ignore(numeric_limits<streamsize>::max(), '\n'); getline(cin, newCustomer.fullName);
        cout << "Адреса: "; getline(cin, newCustomer.address);
        cout << "Пароль: "; getline(cin, inputPassword);
        newCustomer.password = inputPassword;
        for (int i = 0; i < static_cast<int>(ServiceType::TotalServices); ++i)
            newCustomer.serviceDebts[static_cast<ServiceType>(i)] = ServiceInfo{};
        if (dataManager.AddCustomer(newCustomer)) {
            cout << "[УСПІХ] Створено." << endl; dataManager.SaveData();
        }
        else cout << "[ПОМИЛКА] Вже існує." << endl;
    }

    void Admin::DeleteAccount() const
    {
        string targetName;
        cout << "\n--- ВИДАЛЕННЯ ---" << endl;
        cout << "Введіть ПІБ користувача для видалення: ";
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        getline(cin, targetName);

        if (dataManager.FindCustomer(targetName) == nullptr) {
            cout << "[ПОМИЛКА] Користувача не знайдено." << endl;
            return;
        }

        cout << "Ви точно хочете видалити користувача '" << targetName << "'? (y/n): ";
        char confirm;
        cin >> confirm;

        if (confirm == 'y' || confirm == 'Y')
        {
            if (dataManager.DeleteCustomer(targetName)) {
                cout << "[УСПІХ] Обліковий запис видалено." << endl;
                dataManager.SaveData();
            }
            else {
                cout << "[ПОМИЛКА] Не вдалося видалити." << endl;
            }
        }
        else
        {
            cout << "Операцію скасовано." << endl;
        }
    }

    void Admin::UpdateDebt() const
    {
        string targetName;
        cout << "\n--- КЕРУВАННЯ ФІНАНСАМИ ---" << endl;
        cout << "Введіть ПІБ користувача: ";
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        getline(cin, targetName);

        CustomerData* customer = dataManager.FindCustomer(targetName);
        if (!customer) { cout << "[ПОМИЛКА] Не знайдено." << endl; return; }

        int typeChoice = 0;
        do
        {
            cout << "\n------------- РЕДАГУВАННЯ: " << customer->fullName << " -------------" << endl;
            cout << "1. Змінити борг за послугу" << endl;
            cout << "2. Змінити баланс користувача" << endl;
            cout << "3. Повернутися назад" << endl;
            cout << "------------------------------------------------------------" << endl;
            cout << "Вибір: ";
            cin >> typeChoice;

            if (typeChoice == 1)
            {
                cout << "Оберіть послугу: 1.Світло 2.Газ 3.Вода 4.Опалення 5.Сміття" << endl;
                int sChoice; cin >> sChoice;
                ServiceType sType;
                string sName;

                switch (sChoice) {
                case 1: sType = ServiceType::Electricity; sName = "Електроенергія"; break;
                case 2: sType = ServiceType::Gas; sName = "Газ"; break;
                case 3: sType = ServiceType::Water; sName = "Вода"; break;
                case 4: sType = ServiceType::Heating; sName = "Опалення"; break;
                case 5: sType = ServiceType::Garbage; sName = "Сміття"; break;
                default: cout << "Некоректно." << endl; continue;
                }

                cout << "Поточний борг (" << sName << "): " << customer->serviceDebts[sType].currentDebt << endl;
                cout << "Введіть НОВУ суму боргу: ";
                double newDebt; cin >> newDebt;
                if (!cin.fail() && newDebt >= 0) {
                    double diff = newDebt - customer->serviceDebts[sType].currentDebt;
                    customer->serviceDebts[sType].currentDebt = newDebt;
                    customer->totalDebt += diff;

                    Transaction t; t.date = dataManager.GetCurrentTimestamp();
                    t.amount = diff;
                    t.description = "Коригування боргу (" + sName + ") Адміном";
                    t.balanceAfter = customer->balance; // *** ЗАПИС БАЛАНСУ ***
                    customer->history.push_back(t);

                    cout << "[УСПІХ] Борг за " << sName << " оновлено." << endl;
                    dataManager.SaveData();
                }
            }
            else if (typeChoice == 2)
            {
                cout << "Поточний баланс: " << customer->balance << endl;
                cout << "Введіть НОВИЙ баланс: ";
                double newBal; cin >> newBal;
                if (!cin.fail() && newBal >= 0) {
                    customer->balance = newBal;

                    Transaction t; t.date = dataManager.GetCurrentTimestamp();
                    t.amount = newBal;
                    t.description = "Коригування балансу Адміном (Вручну)";
                    t.balanceAfter = customer->balance; // *** ЗАПИС БАЛАНСУ ***
                    customer->history.push_back(t);

                    cout << "[УСПІХ] Баланс оновлено." << endl;
                    dataManager.SaveData();
                }
            }

        } while (typeChoice != 3);
    }

    void Admin::ViewAllAccounts() const
    {
        cout << "\n------------------- ВСІ ОБЛІКОВІ ЗАПИСИ --------------------" << endl;
        if (dataManager.GetAllCustomers().empty()) { cout << "Пусто." << endl; return; }
        cout << fixed << setprecision(2);
        for (const auto& customer : dataManager.GetAllCustomers()) {
            cout << "------------------------------------------------------------" << endl;
            cout << "ПІБ: " << customer.fullName << endl;
            cout << "Борг: " << customer.totalDebt << " грн | Баланс: " << customer.balance << " грн" << endl;
        }
        cout << "------------------------------------------------------------" << endl;
    }
}