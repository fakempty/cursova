#include "DataManager.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <iomanip> 
#include <ctime>

#pragma warning(disable : 4996) 

using namespace std;

namespace UtilitiesPaymentSystem
{
    string DataManager::GetCurrentTimestamp() const
    {
        time_t now = time(0);
        char buf[80];
        struct tm tstruct;
        tstruct = *localtime(&now);
        strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M", &tstruct);
        return string(buf);
    }

    string DataManager::ConvertServiceTypeToString(ServiceType type) const
    {
        switch (type)
        {
        case ServiceType::Electricity: return "Electricity";
        case ServiceType::Gas: return "Gas";
        case ServiceType::Water: return "Water";
        case ServiceType::Heating: return "Heating";
        case ServiceType::Garbage: return "Garbage";
        default: return "Unknown";
        }
    }

    ServiceType DataManager::ConvertStringToServiceType(const string& str) const
    {
        if (str == "Electricity") return ServiceType::Electricity;
        if (str == "Gas") return ServiceType::Gas;
        if (str == "Water") return ServiceType::Water;
        if (str == "Heating") return ServiceType::Heating;
        if (str == "Garbage") return ServiceType::Garbage;
        return ServiceType::TotalServices;
    }

    void DataManager::CalculateTotalDebt(CustomerData& customer) const
    {
        customer.totalDebt = 0.0;
        for (const auto& pair : customer.serviceDebts)
        {
            customer.totalDebt += pair.second.currentDebt;
        }
    }

    DataManager::DataManager()
    {
        LoadData();
    }

    bool DataManager::LoadData()
    {
        ifstream inputFile(dataFilePath);
        if (!inputFile.is_open()) return false;

        CustomerData currentCustomer;
        string line;
        bool isReadingCustomer = false;

        auto resetCustomer = [&]() {
            currentCustomer = CustomerData{};
            for (int i = 0; i < (int)ServiceType::TotalServices; ++i)
                currentCustomer.serviceDebts[(ServiceType)i] = ServiceInfo{};
            };

        while (getline(inputFile, line))
        {
            if (line == "ACCOUNT_START")
            {
                isReadingCustomer = true;
                resetCustomer();
            }
            else if (line == "ACCOUNT_END")
            {
                if (isReadingCustomer)
                {
                    CalculateTotalDebt(currentCustomer);
                    customerAccounts.push_back(currentCustomer);
                    isReadingCustomer = false;
                }
            }
            else if (isReadingCustomer)
            {
                if (line.find("Name:") == 0)
                    currentCustomer.fullName = line.substr(5);
                else if (line.find("Address:") == 0)
                    currentCustomer.address = line.substr(8);
                else if (line.find("Password:") == 0)
                    currentCustomer.password = line.substr(9);
                else if (line.find("Balance:") == 0)
                    currentCustomer.balance = stod(line.substr(8));
                else if (line.find("Hist:") == 0)
                {
                    // *** ОНОВЛЕНИЙ ФОРМАТ ЗАВАНТАЖЕННЯ ***
                    // Hist:Date|Amount|BalanceAfter|Desc
                    string content = line.substr(5);
                    stringstream ss(content);
                    string date, amountStr, balanceStr, desc;

                    getline(ss, date, '|');
                    getline(ss, amountStr, '|');
                    getline(ss, balanceStr, '|'); // Читаємо баланс
                    getline(ss, desc);

                    if (!date.empty() && !amountStr.empty())
                    {
                        Transaction t;
                        t.date = date;
                        t.amount = stod(amountStr);
                        // Якщо файл старий і балансу немає, ставимо 0
                        t.balanceAfter = balanceStr.empty() ? 0.0 : stod(balanceStr);
                        t.description = desc;
                        currentCustomer.history.push_back(t);
                    }
                }
                else
                {
                    size_t colonPos = line.find(':');
                    if (colonPos != string::npos)
                    {
                        string serviceName = line.substr(0, colonPos);
                        string values = line.substr(colonPos + 1);
                        stringstream ss(values);
                        double debt, charge;
                        ss >> debt >> charge;

                        ServiceType type = ConvertStringToServiceType(serviceName);
                        if (type != ServiceType::TotalServices)
                        {
                            currentCustomer.serviceDebts[type].currentDebt = debt;
                            currentCustomer.serviceDebts[type].lastMonthCharge = charge;
                        }
                    }
                }
            }
        }
        inputFile.close();
        return true;
    }

    bool DataManager::SaveData() const
    {
        ofstream outputFile(dataFilePath);

        if (!outputFile.is_open())
        {
            cerr << "Error: Could not open file for writing: " << dataFilePath << endl;
            return false;
        }

        for (const auto& customer : customerAccounts)
        {
            outputFile << "ACCOUNT_START" << endl;
            outputFile << "Name:" << customer.fullName << endl;
            outputFile << "Address:" << customer.address << endl;
            outputFile << "Password:" << customer.password << endl;
            outputFile << "Balance:" << customer.balance << endl;

            for (const auto& pair : customer.serviceDebts)
            {
                outputFile << ConvertServiceTypeToString(pair.first)
                    << ":" << pair.second.currentDebt
                    << " " << pair.second.lastMonthCharge << endl;
            }

            // *** ОНОВЛЕНИЙ ФОРМАТ ЗБЕРЕЖЕННЯ ***
            for (const auto& t : customer.history)
            {
                outputFile << "Hist:" << t.date
                    << "|" << t.amount
                    << "|" << t.balanceAfter
                    << "|" << t.description << endl;
            }

            outputFile << "ACCOUNT_END" << endl;
        }
        outputFile.close();
        return true;
    }

    CustomerData* DataManager::FindCustomer(const string& fullName)
    {
        for (auto& customer : customerAccounts)
        {
            if (customer.fullName == fullName)
            {
                return &customer;
            }
        }
        return nullptr;
    }

    bool DataManager::AddCustomer(const CustomerData& newCustomer)
    {
        if (FindCustomer(newCustomer.fullName) != nullptr)
        {
            return false;
        }
        else
        {
            customerAccounts.push_back(newCustomer);
            return true;
        }
    }

    bool DataManager::DeleteCustomer(const string& fullName)
    {
        auto initialSize = customerAccounts.size();

        customerAccounts.erase(
            remove_if(customerAccounts.begin(), customerAccounts.end(),
                [&fullName](const CustomerData& cust)
                {
                    return cust.fullName == fullName;
                }),
            customerAccounts.end());

        return customerAccounts.size() < initialSize;
    }

    const CustomerDataList& DataManager::GetAllCustomers() const
    {
        return customerAccounts;
    }

} // namespace UtilitiesPaymentSystem