#include "Customer.h"
#include <iostream>
#include <limits>
#include <iomanip> 
#include <algorithm> 

using namespace std;

namespace UtilitiesPaymentSystem
{
    Customer::Customer(const string& name, const string& password,
        DataManager& manager, const string& fullName)
        : User(name, password), dataManager(manager), customerFullName(fullName)
    {
    }

    void Customer::ShowMenu() const
    {
        int choice;
        do
        {
            cout << "\n------------------------------------------------------------" << endl;
            cout << "                  ПАНЕЛЬ КЛІЄНТА (" << customerFullName << ")" << endl;
            cout << "------------------------------------------------------------" << endl;

            cout << "1. Переглянути борги та баланс" << endl;
            cout << "2. Поповнити баланс" << endl;
            cout << "3. Оплатити послуги" << endl;
            cout << "4. Історія транзакцій" << endl;
            cout << "5. Вихід" << endl;
            cout << "------------------------------------------------------------" << endl;
            cout << "Ваш вибір: ";

            cin >> choice;
            if (cin.fail()) { cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n'); choice = 0; }

            switch (choice)
            {
            case 1: ViewDebts(); break;
            case 2: TopUpBalance(); break;
            case 3: MakePayment(); break;
            case 4: ViewHistory(); break;
            case 5: cout << "Вихід з облікового запису." << endl; break;
            default: cout << "Некоректний вибір. Спробуйте ще раз." << endl; break;
            }
        } while (choice != 5);
    }

    void Customer::ViewDebts() const
    {
        CustomerData* customer = dataManager.FindCustomer(customerFullName);
        if (!customer) return;

        cout << "\n---------------------- СТАН РАХУНКУ ------------------------" << endl;
        cout << fixed << setprecision(2);
        cout << "💰 ВАШ БАЛАНС: " << customer->balance << " грн" << endl;
        cout << "------------------------------------------------------------" << endl;

        map<ServiceType, string> serviceNames = {
            {ServiceType::Electricity, "Електроенергія"}, {ServiceType::Gas, "Газ"},
            {ServiceType::Water, "Вода"}, {ServiceType::Heating, "Опалення"},
            {ServiceType::Garbage, "Сміття"}
        };

        for (const auto& pair : customer->serviceDebts)
        {
            if (pair.first == ServiceType::TotalServices) continue;
            cout << "  " << serviceNames[pair.first] << ": Борг " << pair.second.currentDebt << " грн" << endl;
        }
        cout << "------------------------------------------------------------" << endl;
        cout << "🔴 Загальний борг: " << customer->totalDebt << " грн" << endl;
    }

    void Customer::TopUpBalance() const
    {
        CustomerData* customer = dataManager.FindCustomer(customerFullName);
        if (!customer) return;

        cout << "\n------------------- ПОПОВНЕННЯ БАЛАНСУ ---------------------" << endl;
        cout << "Введіть суму поповнення: ";
        double amount;
        cin >> amount;

        if (amount <= 0 || cin.fail()) {
            cout << "[ПОМИЛКА] Некоректна сума." << endl;
            cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return;
        }

        customer->balance += amount;

        Transaction t;
        t.date = dataManager.GetCurrentTimestamp();
        t.amount = amount;
        t.description = "Поповнення балансу (Термінал)";
        t.balanceAfter = customer->balance; // *** ЗАПИСУЄМО ПОТОЧНИЙ БАЛАНС ***
        customer->history.push_back(t);

        cout << fixed << setprecision(2);
        cout << "✅ Баланс поповнено. Поточний баланс: " << customer->balance << " грн" << endl;
        dataManager.SaveData();
    }

    void Customer::MakePayment() const
    {
        CustomerData* customer = dataManager.FindCustomer(customerFullName);
        if (!customer) return;

        int choice = 0;

        do
        {
            ViewDebts();

            if (customer->totalDebt <= 0) {
                cout << "\n🎉 Вітаємо! У вас немає боргів." << endl;
                return;
            }

            cout << "\n--------------------- ОПЛАТА ПОСЛУГ ------------------------" << endl;
            cout << "1. Електроенергія\n2. Газ\n3. Вода\n4. Опалення\n5. Сміття\n6. ОПЛАТИТИ ВСЕ РАЗОМ\n7. Назад до меню" << endl;
            cout << "------------------------------------------------------------" << endl;
            cout << "Оберіть послугу для оплати: ";

            cin >> choice;
            if (cin.fail()) { cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n'); choice = 0; }

            if (choice == 7) break;

            ServiceType targetService = ServiceType::TotalServices;

            switch (choice) {
            case 1: targetService = ServiceType::Electricity; break;
            case 2: targetService = ServiceType::Gas; break;
            case 3: targetService = ServiceType::Water; break;
            case 4: targetService = ServiceType::Heating; break;
            case 5: targetService = ServiceType::Garbage; break;
            case 6: targetService = ServiceType::TotalServices; break;
            default: cout << "Некоректний вибір." << endl; continue;
            }

            double neededAmount = 0.0;
            if (targetService == ServiceType::TotalServices) {
                neededAmount = customer->totalDebt;
            }
            else {
                neededAmount = customer->serviceDebts[targetService].currentDebt;
            }

            if (neededAmount <= 0) {
                cout << "✅ За цією послугою немає боргу." << endl;
                continue;
            }

            cout << fixed << setprecision(2);
            cout << "До сплати: " << neededAmount << " грн. Ваш баланс: " << customer->balance << " грн." << endl;

            if (customer->balance >= neededAmount)
            {
                ProcessPayment(customer, neededAmount, targetService);
            }
            else
            {
                double deficit = neededAmount - customer->balance;
                cout << "❌ Не вистачає: " << deficit << " грн." << endl;

                cout << "1. Доплатити різницю (Поповнити баланс і списати все)" << endl;

                if (targetService != ServiceType::TotalServices) {
                    cout << "2. Сплатити частину (" << customer->balance << " грн)" << endl;
                    cout << "3. Скасувати" << endl;
                }
                else {
                    cout << "2. Скасувати" << endl;
                }

                int subChoice; cin >> subChoice;

                if (subChoice == 1)
                {
                    cout << "Внесіть " << deficit << " грн (або більше): ";
                    double topUp; cin >> topUp;
                    if (topUp >= deficit) {
                        customer->balance += topUp;

                        Transaction t;
                        t.date = dataManager.GetCurrentTimestamp();
                        t.amount = topUp;
                        t.description = "Доплата для погашення боргу";
                        t.balanceAfter = customer->balance; // *** ЗАПИСУЄМО БАЛАНС ***
                        customer->history.push_back(t);

                        ProcessPayment(customer, neededAmount, targetService);
                    }
                    else {
                        cout << "Недостатньо коштів. Операцію скасовано." << endl;
                    }
                }
                else if (subChoice == 2 && targetService != ServiceType::TotalServices)
                {
                    ProcessPayment(customer, customer->balance, targetService);
                }
                else {
                    cout << "Операцію скасовано." << endl;
                }
            }

        } while (choice != 7);
    }

    void Customer::ProcessPayment(CustomerData* customer, double amountToPay, ServiceType specificService) const
    {
        if (amountToPay > customer->balance) return;

        customer->balance -= amountToPay;

        Transaction t;
        t.date = dataManager.GetCurrentTimestamp();
        t.amount = -amountToPay;

        string serviceName;
        switch (specificService) {
        case ServiceType::Electricity: serviceName = "Електроенергія"; break;
        case ServiceType::Gas: serviceName = "Газ"; break;
        case ServiceType::Water: serviceName = "Вода"; break;
        case ServiceType::Heating: serviceName = "Опалення"; break;
        case ServiceType::Garbage: serviceName = "Сміття"; break;
        default: serviceName = "Невідомо"; break;
        }

        if (specificService == ServiceType::TotalServices) {
            t.description = "Оплата всіх боргів";
            double remaining = amountToPay;
            for (auto& pair : customer->serviceDebts) {
                if (pair.second.currentDebt > 0 && remaining > 0) {
                    double pay = std::min(pair.second.currentDebt, remaining);
                    pair.second.currentDebt -= pay;
                    remaining -= pay;
                }
            }
            customer->totalDebt -= amountToPay;
        }
        else {
            t.description = "Оплата послуги: " + serviceName;

            customer->serviceDebts[specificService].currentDebt -= amountToPay;
            customer->totalDebt -= amountToPay;
        }

        t.balanceAfter = customer->balance; // *** ЗАПИСУЄМО ЗАЛИШОК БАЛАНСУ ***
        customer->history.push_back(t);
        cout << "✅ Оплату проведено успішно! Залишок на балансі: " << customer->balance << " грн." << endl;
        dataManager.SaveData();
    }

    // *** ОНОВЛЕНИЙ ВИВІД ІСТОРІЇ (З БАЛАНСОМ) ***
    void Customer::ViewHistory() const
    {
        CustomerData* customer = dataManager.FindCustomer(customerFullName);
        if (!customer) return;

        cout << "\n------------------- ІСТОРІЯ ТРАНЗАКЦІЙ ---------------------" << endl;
        if (customer->history.empty()) {
            cout << "Історія порожня." << endl;
            return;
        }

        // Розширюємо заголовок
        cout << left << setw(18) << "ДАТА" << setw(50) << "ОПИС" << setw(15) << "СУМА" << "ЗАЛИШОК" << endl;
        cout << "--------------------------------------------------------------------------------------------" << endl;
        for (const auto& t : customer->history)
        {
            string amountStr;
            if (t.description.find("Коригування") != string::npos) {
                amountStr = to_string((int)t.amount);
            }
            else {
                amountStr = (t.amount > 0 ? "+" : "") + to_string((int)t.amount);
            }

            cout << left << setw(18) << t.date
                << setw(50) << t.description
                << setw(15) << (amountStr + " грн")
                << "бал: " << (int)t.balanceAfter << " грн" << endl; // *** ВИВОДИМО БАЛАНС ***
        }
        cout << "--------------------------------------------------------------------------------------------" << endl;
    }

} // namespace UtilitiesPaymentSystem